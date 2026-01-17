// Run with --benchmark_out=<benchmarkResults/benchmark.json>

#include <absl/container/flat_hash_map.h>
#include <absl/container/node_hash_map.h>
#include <benchmark/benchmark.h>
#include <random>

static constexpr size_t VALUE_PAYLOAD_SIZE = 256;
static constexpr size_t KEY_PAYLOAD_SIZE = 256 - sizeof(int);

struct MapKeyT
{
	MapKeyT() = default;

	MapKeyT(int v) : value(v) {}

	int value;
	char payload[KEY_PAYLOAD_SIZE];

	bool operator<(const MapKeyT& other) const { return value < other.value; }
	bool operator==(const MapKeyT& other) const { return value == other.value; }

	template <typename H>
	friend H AbslHashValue(H h, const MapKeyT& k)
	{
		return H::combine(std::move(h), k.value);
	}
};

namespace std
{
	template <>
	struct hash<MapKeyT>
	{
		size_t operator()(const MapKeyT& k) const noexcept
		{
			return absl::Hash<MapKeyT>{}(k);
		}
	};
}

struct MapValueT
{
	char payload[VALUE_PAYLOAD_SIZE];
};

template <class MapT>
static decltype(auto) makeMap(const int mapSize)
{
	MapT map;
	for (int i = 0; i < mapSize; ++i)
	{
		map.emplace(i, MapValueT{});
	}

	return map;
}

template <class MapT>
static void benchMarkMapFind(benchmark::State& state)
{
	int mapSize = state.range(0);
	auto map = makeMap<MapT>(mapSize);

	std::mt19937 generator(42);
	std::uniform_int_distribution dist(0, mapSize - 1);

	for (auto _ : state)
	{
		auto res = map.find(dist(generator));
		benchmark::DoNotOptimize(res);
	}
}

using KeyT = MapKeyT;
using ValueT = MapValueT;
using AbslFlatMap = absl::flat_hash_map<KeyT, ValueT>;
using AbslNodeMap = absl::node_hash_map<KeyT, ValueT>;
using StdUnorderedMap = std::unordered_map<KeyT, ValueT>;

#define REGISTER_BENCHMARK_FOR_MAP(MapType) \
	BENCHMARK_TEMPLATE(benchMarkMapFind, MapType) \
	->Arg(2)->Arg(4)->Arg(6)->Arg(8)->Arg(12)->Arg(16)->Arg(24) \
	->Arg(32)->Arg(48)->Arg(64)->Arg(96)->Arg(128)->Arg(192)->Arg(256) \
	->Arg(384)->Arg(512)->Arg(768)->Arg(1024)->Arg(1536)->Arg(2048)->Arg(3072) \
	->Arg(4096)->Arg(6144)->Arg(8192)->Arg(12288)->Arg(16384)->Arg(24576)->Arg(32768) \
	->Arg(49152)->Arg(65536)->Arg(98304)->Arg(131072);

REGISTER_BENCHMARK_FOR_MAP(AbslFlatMap)
REGISTER_BENCHMARK_FOR_MAP(AbslNodeMap)
REGISTER_BENCHMARK_FOR_MAP(StdUnorderedMap)

BENCHMARK_MAIN();
