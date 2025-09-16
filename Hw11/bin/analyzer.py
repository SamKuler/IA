import pandas as pd
import matplotlib.pyplot as plt
import numpy as np
import re

def read_and_clean_csv(filepath):
    with open(filepath, 'r') as f:
        lines = f.readlines()
    data_lines = []
    for line in lines:
        if not line.startswith("Matrix Size"):
            data_lines.append(line.strip())
    df = pd.DataFrame([x.split(",") for x in data_lines if x])
    df.columns = ["Matrix Size", "Num Trials", "Serial Time Average(ms)", "Parallel Time Average(ms)", "CUDA Time Average(ms)"]
    return df

df = read_and_clean_csv("results.csv")

for col in ["Serial Time Average(ms)", "Parallel Time Average(ms)", "CUDA Time Average(ms)"]:
    df[col] = pd.to_numeric(df[col], errors='coerce')
for id,sz in enumerate(df["Matrix Size"]):
    ptn =  r"\d+"
    match = re.match(ptn, sz)
    if match:
        df["Matrix Size"][id] = match.group(0)
df["Matrix Size"] = df["Matrix Size"].astype(str)

bar_width = 0.22
index = np.arange(len(df))

plt.figure(figsize=(10, 6))
plt.rcParams.update({'font.family': 'Times New Roman', 'font.size': 12})
plt.bar(index - bar_width, df["Serial Time Average(ms)"], width=bar_width, label="Serial")
plt.bar(index, df["Parallel Time Average(ms)"], width=bar_width, label="Parallel")
plt.bar(index + bar_width, df["CUDA Time Average(ms)"], width=bar_width, label="CUDA")

plt.xlabel("Matrix Size")
plt.ylabel("Average Time (ms)")
plt.yscale("log")
plt.title("Matrix Multiplication Time Comparison")
plt.xticks(index, df["Matrix Size"])
plt.legend()
plt.tight_layout()
plt.savefig("overview.png", dpi=200)
plt.show()


boost_par =  df['Serial Time Average(ms)'] / df['Parallel Time Average(ms)']
boost_cuda = df['Serial Time Average(ms)'] / df['CUDA Time Average(ms)']

print("Speedup:")
for sz, bp, bc in zip(df["Matrix Size"], boost_par, boost_cuda):
    print(f"Matrix Size {sz}: Parallel Speedup = {bp:.2f}, CUDA Speedup = {bc:.2f}")


