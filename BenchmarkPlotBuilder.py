import json
import matplotlib.pyplot as plt

keyTypeSize = "256"
valueTypeSize = "256"
with open("benchmarkResults/benchmark" + keyTypeSize + "x" + valueTypeSize + ".json") as f:
    data = json.load(f)

bench_data = {}

for bench in data["benchmarks"]:
    [name, size] = bench["name"].split("/")
    name = name.split('<')[1].split('>')[0]
    time_ns = bench["real_time"]
    if name not in bench_data:
        bench_data[name] = []
    bench_data[name].append((size, time_ns))

plt.figure(figsize=(30,10))
for name, points in bench_data.items():
    sizes, times = zip(*points)
    plt.plot(sizes, times, marker='o', label=name)

plt.xlabel('Number of elements')
plt.ylabel('Time (ns)')
plt.title('One elements access time. Key type size = {} (bytes). Value type size = {} (bytes)'
          .format(keyTypeSize, valueTypeSize))
plt.grid(True, which='both', linestyle='--', alpha=0.5)
plt.legend()
plt.show()