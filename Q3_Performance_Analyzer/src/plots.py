
import csv
import os
import matplotlib.pyplot as plt

BASE_DIR = os.path.dirname(os.path.abspath(__file__))
CSV_FILE = os.path.join(BASE_DIR, "..", "metrics.csv")
FIGURE_DIR = os.path.join(BASE_DIR, "..", "figures")

os.makedirs(FIGURE_DIR, exist_ok=True)

data = []

with open(CSV_FILE, "r") as file:
    reader = csv.DictReader(file)

    for row in reader:
        data.append(row)

sizes = sorted(set(int(row["n"]) for row in data))
processes = sorted(set(int(row["p"]) for row in data))

def get_values(n, column):
    values = []

    for p in processes:
        for row in data:
            if int(row["n"]) == n and int(row["p"]) == p:
                values.append(float(row[column]))
                break

    return values

# 1. Execution Time
plt.figure(figsize=(9, 5))

for n in sizes:
    plt.plot(processes, get_values(n, "parallel_time"),
             marker="o", label="N = " + str(n))

plt.xlabel("Number of Processes")
plt.ylabel("Execution Time (seconds)")
plt.title("Execution Time Comparison")
plt.legend()
plt.grid(True)
plt.savefig(os.path.join(FIGURE_DIR, "execution_time.png"))
plt.close()

# 2. Speedup
plt.figure(figsize=(9, 5))

for n in sizes:
    plt.plot(processes, get_values(n, "speedup"),
             marker="o", label="N = " + str(n))

plt.plot(processes, processes, "--", label="Ideal Speedup")

plt.xlabel("Number of Processes")
plt.ylabel("Speedup")
plt.title("Speedup Comparison")
plt.legend()
plt.grid(True)
plt.savefig(os.path.join(FIGURE_DIR, "speedup.png"))
plt.close()

# 3. Efficiency
plt.figure(figsize=(9, 5))

for n in sizes:
    plt.plot(processes, get_values(n, "efficiency"),
             marker="o", label="N = " + str(n))

plt.xlabel("Number of Processes")
plt.ylabel("Efficiency")
plt.title("Parallel Efficiency")
plt.legend()
plt.grid(True)
plt.savefig(os.path.join(FIGURE_DIR, "efficiency.png"))
plt.close()

# 4. Overhead
plt.figure(figsize=(9, 5))

for n in sizes:
    plt.plot(processes, get_values(n, "overhead"),
             marker="o", label="N = " + str(n))

plt.xlabel("Number of Processes")
plt.ylabel("Overhead (seconds)")
plt.title("Parallel Overhead")
plt.legend()
plt.grid(True)
plt.savefig(os.path.join(FIGURE_DIR, "overhead.png"))
plt.close()

# 5. Dashboard
fig, axes = plt.subplots(2, 2, figsize=(12, 8))

for n in sizes:
    axes[0, 0].plot(processes, get_values(n, "parallel_time"),
                    marker="o", label=str(n))
    axes[0, 1].plot(processes, get_values(n, "speedup"),
                    marker="o", label=str(n))
    axes[1, 0].plot(processes, get_values(n, "efficiency"),
                    marker="o", label=str(n))
    axes[1, 1].plot(processes, get_values(n, "overhead"),
                    marker="o", label=str(n))

axes[0, 0].set_title("Execution Time")
axes[0, 1].set_title("Speedup")
axes[1, 0].set_title("Efficiency")
axes[1, 1].set_title("Overhead")

for ax in axes.flat:
    ax.set_xlabel("Processes")
    ax.grid(True)
    ax.legend(title="N")

plt.tight_layout()
plt.savefig(os.path.join(FIGURE_DIR, "dashboard.png"))
plt.close()

print("All five graphs generated successfully.")
print("Saved in:", FIGURE_DIR)
