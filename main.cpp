#include <absl/container/flat_hash_map.h>
#include <absl/container/node_hash_map.h>
#include <benchmark/benchmark.h>
#include <random>

struct MapValueT
{
	static constexpr size_t PAYLOAD_SIZE = 1;
	char payload[PAYLOAD_SIZE];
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

using KeyT = int;
using ValueT = MapValueT;
using AbslFlatMap = absl::flat_hash_map<KeyT, ValueT>;
using AbslNodeMap = absl::node_hash_map<KeyT, ValueT>;
using StdUnorderedMap = std::unordered_map<KeyT, ValueT>;
using StdMap = std::map<KeyT, ValueT>;

#define REGISTER_BENCHMARK_FOR_MAP(MapType) \
	BENCHMARK_TEMPLATE(benchMarkMapFind, MapType) \
	->RangeMultiplier(2)->Range(1, std::pow(2, 17));

REGISTER_BENCHMARK_FOR_MAP(AbslFlatMap)
REGISTER_BENCHMARK_FOR_MAP(AbslNodeMap)
REGISTER_BENCHMARK_FOR_MAP(StdUnorderedMap)
REGISTER_BENCHMARK_FOR_MAP(StdMap)

BENCHMARK_MAIN();
