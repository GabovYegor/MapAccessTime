// Run with --benchmark_out=<benchmarkResults/benchmark.json>

#include <absl/container/flat_hash_map.h>
#include <absl/container/node_hash_map.h>
#include <absl/container/btree_map.h>
#include <benchmark/benchmark.h>
#include <random>

static constexpr float findProbability = 0.9f;
static constexpr size_t KEY_PAYLOAD_SIZE = 16 - sizeof(int);
static constexpr size_t VALUE_PAYLOAD_SIZE = 16;

struct MapKeyT
{
	MapKeyT() = default;

	MapKeyT(int v) : value(v)
	{
	}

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
	int size = state.range(0);
	int findOffset = static_cast<int>(size * (1 - findProbability));
	auto map = makeMap<MapT>(size);

	std::mt19937 generator(42); // Const seed here in purpose
	std::uniform_int_distribution dist(0, size - 1);

	for (auto _ : state)
	{
		auto res = map.find(dist(generator) + findOffset);
		benchmark::DoNotOptimize(res);
	}
}

using KeyT = MapKeyT;
using ValueT = MapValueT;
using AbslFlatMap = absl::flat_hash_map<KeyT, ValueT>;
using AbslNodeMap = absl::node_hash_map<KeyT, ValueT>;
using StdUnorderedMap = std::unordered_map<KeyT, ValueT>;

using StdMap = std::map<KeyT, ValueT>;
using AbslBTreeMap = absl::btree_map<KeyT, ValueT>;

static void customArgumentGenerator(benchmark::Benchmark* b)
{
	static constexpr int MAX_SIZE = 2 << 15;
	for (int arg = 2; arg <= MAX_SIZE; arg *= 2)
	{
		b->Arg(arg);
		b->Arg(arg + arg / 2);
	}
}

#define REGISTER_BENCHMARK_FOR_MAP(MapType) \
	BENCHMARK_TEMPLATE(benchMarkMapFind, MapType)->Apply(customArgumentGenerator);

REGISTER_BENCHMARK_FOR_MAP(AbslFlatMap)
REGISTER_BENCHMARK_FOR_MAP(AbslNodeMap)
REGISTER_BENCHMARK_FOR_MAP(StdUnorderedMap)
REGISTER_BENCHMARK_FOR_MAP(StdMap)
REGISTER_BENCHMARK_FOR_MAP(AbslBTreeMap)

BENCHMARK_MAIN();
