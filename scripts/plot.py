import json
import os

import pandas as pd
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt


RESULTS_DIR = os.path.join("build", "results")
JSON_PATH = os.path.join(RESULTS_DIR, "bench.json")
TABLE_PATH = os.path.join(RESULTS_DIR, "table.md")


def load_data(path):
    with open(path, "r", encoding="utf-8") as f:
        return json.load(f)


def to_dataframe(data):
    rows = []
    for b in data["benchmarks"]:
        if b.get("aggregate_name") != "median":
            continue
        rows.append({
            "name": b["name"].replace("_median", ""),
            "time_ms": b["real_time"],
            "allocs": b.get("allocs", 0),
            "bytes": b.get("bytes", 0),
            "avg_block": b.get("avg_block", 0),
        })
    return pd.DataFrame(rows)


def save_table(df):
    df_sorted = df.sort_values("name")
    with open(TABLE_PATH, "w", encoding="utf-8") as f:
        f.write(df_sorted.to_markdown(index=False, floatfmt=".3f"))
    print(f"Wrote {TABLE_PATH}")


def save_plots(df):
    scenarios = {
        "Build": "BM_Build_",
        "InsertMid": "BM_InsertMid_",
        "InsertKey": "BM_InsertKey_",
        "Find": "BM_Find_",
        "Particles": "BM_Particles_",
        "EnemyPool": "BM_EnemyPool_",
    }

    for scenario, prefix in scenarios.items():
        d = df[df["name"].str.startswith(prefix)].copy()
        if d.empty:
            continue

        d["label"] = d["name"].str.replace(prefix, "", regex=False)

        # --- time: linear ---
        d_time = d.sort_values("time_ms")
        plt.figure(figsize=(10, 6))
        plt.barh(d_time["label"], d_time["time_ms"])
        plt.xlabel("time, ms")
        plt.title(f"{scenario}: time")
        plt.tight_layout()
        plt.savefig(os.path.join(RESULTS_DIR, f"{scenario.lower()}_time.png"), dpi=150)
        plt.close()

        # --- time: log ---
        plt.figure(figsize=(10, 6))
        plt.barh(d_time["label"], d_time["time_ms"])
        plt.xscale("log")
        plt.xlabel("time, ms (log scale)")
        plt.title(f"{scenario}: time (log scale)")
        plt.tight_layout()
        plt.savefig(os.path.join(RESULTS_DIR, f"{scenario.lower()}_time_log.png"), dpi=150)
        plt.close()

        # --- allocs: linear ---
        d_alloc = d[d["allocs"] > 0].sort_values("allocs")
        if not d_alloc.empty:
            plt.figure(figsize=(10, 6))
            plt.barh(d_alloc["label"], d_alloc["allocs"])
            plt.xlabel("allocations")
            plt.title(f"{scenario}: allocations")
            plt.tight_layout()
            plt.savefig(os.path.join(RESULTS_DIR, f"{scenario.lower()}_allocs.png"), dpi=150)
            plt.close()

            # --- allocs: log ---
            plt.figure(figsize=(10, 6))
            plt.barh(d_alloc["label"], d_alloc["allocs"])
            plt.xscale("log")
            plt.xlabel("allocations (log scale)")
            plt.title(f"{scenario}: allocations (log scale)")
            plt.tight_layout()
            plt.savefig(os.path.join(RESULTS_DIR, f"{scenario.lower()}_allocs_log.png"), dpi=150)
            plt.close()

        # --- fragmentation: linear ---
        d_frag = d[d["avg_block"] > 0].sort_values("avg_block")
        if not d_frag.empty:
            plt.figure(figsize=(10, 6))
            plt.barh(d_frag["label"], d_frag["avg_block"])
            plt.xlabel("avg block size, bytes")
            plt.title(f"{scenario}: fragmentation (avg_block)")
            plt.tight_layout()
            plt.savefig(os.path.join(RESULTS_DIR, f"{scenario.lower()}_frag.png"), dpi=150)
            plt.close()

            # --- fragmentation: log ---
            plt.figure(figsize=(10, 6))
            plt.barh(d_frag["label"], d_frag["avg_block"])
            plt.xscale("log")
            plt.xlabel("avg block size, bytes (log scale)")
            plt.title(f"{scenario}: fragmentation (avg_block, log scale)")
            plt.tight_layout()
            plt.savefig(os.path.join(RESULTS_DIR, f"{scenario.lower()}_frag_log.png"), dpi=150)
            plt.close()

    print(f"Wrote scenario plots to {RESULTS_DIR}")


def main():
    data = load_data(JSON_PATH)
    df = to_dataframe(data)
    save_table(df)
    save_plots(df)


if __name__ == "__main__":
    main()