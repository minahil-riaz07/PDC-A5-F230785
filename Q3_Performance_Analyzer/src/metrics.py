
import csv
import os
import statistics

BASE_DIR = os.path.dirname(os.path.abspath(__file__))
INPUT_FILE = os.path.join(BASE_DIR, "..", "raw_timings.csv")
OUTPUT_FILE = os.path.join(BASE_DIR, "..", "metrics.csv")


def read_timings():
    timings = {}

    with open(INPUT_FILE, "r") as file:
        reader = csv.DictReader(file)

        for row in reader:
            n = int(row["n"])
            p = int(row["p"])
            time_taken = float(row["time_sec"])

            key = (n, p)

            if key not in timings:
                timings[key] = []

            timings[key].append(time_taken)

    return timings


def calculate_metrics(timings):
    results = []

    sizes = sorted(set(n for n, p in timings.keys()))

    for n in sizes:

        serial_time = statistics.median(timings[(n, 1)])

        for p in sorted(set(p for size, p in timings.keys() if size == n)):

            parallel_time = statistics.median(timings[(n, p)])

            speedup = serial_time / parallel_time
            efficiency = speedup / p
            cost = parallel_time * p
            overhead = cost - serial_time

            if p > 1:
                serial_fraction = (
                    (1 / speedup) - (1 / p)
                ) / (1 - (1 / p))
            else:
                serial_fraction = 0.0

            results.append({
                "n": n,
                "p": p,
                "serial_time": serial_time,
                "parallel_time": parallel_time,
                "speedup": speedup,
                "efficiency": efficiency,
                "cost": cost,
                "overhead": overhead,
                "serial_fraction": serial_fraction
            })

    return results


def save_metrics(results):
    with open(OUTPUT_FILE, "w") as file:

        writer = csv.DictWriter(
            file,
            fieldnames=[
                "n", "p", "serial_time", "parallel_time",
                "speedup", "efficiency", "cost",
                "overhead", "serial_fraction"
            ]
        )

        writer.writeheader()
        writer.writerows(results)


def display_results(results):

    print("\nPERFORMANCE ANALYSIS")
    print("-" * 105)

    print(
        "{:<12} {:<5} {:<12} {:<12} {:<10} {:<12} {:<12}".format(
            "N", "P", "Serial(s)", "Parallel(s)",
            "Speedup", "Efficiency", "Overhead"
        )
    )

    print("-" * 105)

    for row in results:
        print(
            "{:<12} {:<5} {:<12.6f} {:<12.6f} "
            "{:<10.3f} {:<12.3f} {:<12.6f}".format(
                row["n"],
                row["p"],
                row["serial_time"],
                row["parallel_time"],
                row["speedup"],
                row["efficiency"],
                row["overhead"]
            )
        )

    print("-" * 105)


def main():

    if not os.path.exists(INPUT_FILE):
        print("raw_timings.csv not found. Run main.py first.")
        return

    timings = read_timings()
    results = calculate_metrics(timings)

    save_metrics(results)
    display_results(results)

    print("\nMetrics saved to:", OUTPUT_FILE)


if __name__ == "__main__":
    main()
