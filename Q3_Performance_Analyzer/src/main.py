
import subprocess
import csv
import statistics
import os

SIZES = [10**6, 10**7, 10**8]
PROCESSES = [1, 2, 4, 8]
REPEATS = 5

BASE_DIR = os.path.dirname(os.path.abspath(__file__))
PROGRAM = os.path.join(BASE_DIR, "sum_benchmark")
OUTPUT = os.path.join(BASE_DIR, "..", "raw_timings.csv")


def run_program(mode, n, processes):

    command = [
        "mpirun", "--oversubscribe",
        "-np", str(processes),
        PROGRAM, mode, str(n)
    ]

    result = subprocess.run(
        command,
        stdout=subprocess.PIPE,
        stderr=subprocess.PIPE,
        universal_newlines=True,
        check=True
    )

    for line in result.stdout.splitlines():
        if line.startswith("TIME,"):
            parts = line.split(",")
            return float(parts[1]), int(parts[2])

    raise RuntimeError("Timing information not found")


def main():

    results = []

    print("Starting performance experiments...\n")

    for n in SIZES:

        # Serial execution
        for run in range(1, REPEATS + 1):

            time_taken, total = run_program("serial", n, 1)

            expected = n * (n + 1) // 2

            if total != expected:
                raise ValueError("Serial result is incorrect")

            results.append({
                "workload": "sum",
                "n": n,
                "p": 1,
                "run": run,
                "time_sec": time_taken
            })

        serial_times = [
            row["time_sec"] for row in results
            if row["n"] == n and row["p"] == 1
        ]

        serial_median = statistics.median(serial_times)

        print(
            "N={}, Serial median={:.6f}s".format(
                n, serial_median
            )
        )

        # Parallel execution
        for p in PROCESSES:

            for run in range(1, REPEATS + 1):

                time_taken, total = run_program(
                    "parallel", n, p
                )

                expected = n * (n + 1) // 2

                if total != expected:
                    raise ValueError(
                        "Incorrect result for N={}, P={}".format(n, p)
                    )

                results.append({
                    "workload": "sum",
                    "n": n,
                    "p": p,
                    "run": run,
                    "time_sec": time_taken
                })

            parallel_times = [
                row["time_sec"] for row in results
                if row["n"] == n and row["p"] == p
                and row["run"] != "median"
            ]

            median_time = statistics.median(parallel_times)

            print(
                "N={}, Processes={}, Median={:.6f}s".format(
                    n, p, median_time
                )
            )

    # Save all individual timings
    with open(OUTPUT, "w") as file:

        writer = csv.DictWriter(
            file,
            fieldnames=[
                "workload", "n", "p", "run", "time_sec"
            ]
        )

        writer.writeheader()
        writer.writerows(results)

    print("\nAll experiments completed.")
    print("Results saved to: {}".format(OUTPUT))


if __name__ == "__main__":
    main()
