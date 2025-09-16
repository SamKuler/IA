import pandas as pd
import matplotlib.pyplot as plt
import seaborn as sns

# Read data
try:
    df = pd.read_csv('result.csv')
except FileNotFoundError:
    try:
        df = pd.read_csv('bin/result.csv')
    except FileNotFoundError:
        raise FileNotFoundError("result.csv not found in the current directory or bin directory.")


# Set plotting style
sns.set(style="whitegrid")
plt.rcParams.update({'font.size': 16})
plt.rcParams.update({'font.family': 'Times New Roman'})
plt.rcParams.update({'figure.dpi': 300})

# Chart 1: Performance trend with fixed pattern_length (log scale)
def plot_fixed_pattern(length=20):
    data = df[df['pattern_length'] == length]
    
    plt.figure(figsize=(12, 6))
    for algo in ['kmp', 'bm', 'bf']:
        plt.plot(data['text_length'], 
                data[f'{algo}_search_time(ms)'], 
                marker='o', 
                label=f'{algo.upper()} Search Time')
        plt.plot(data['text_length'],
                data[f'{algo}_whole_time(ms)'],
                marker='x',
                linestyle='--',
                label=f'{algo.upper()} Whole Time')
    
    plt.xscale('log')
    plt.yscale('log')
    plt.title('Algorithm Performance Comparison (Pattern Length=20)')
    plt.xlabel('Text Length (log scale)')
    plt.ylabel('Search Time (ms, log scale)')
    plt.legend()
    plt.grid(True, which="both", ls="--")
    plt.savefig('random1.png')
    plt.show()

# Chart 2: Impact of pattern length with fixed text_length
def plot_fixed_text(length=1e8):
    data = df[df['text_length'] == length].sort_values('pattern_length')
    
    plt.figure(figsize=(12, 6))
    x = range(len(data))
    width = 0.25
    
    for i, algo in enumerate(['kmp', 'bm', 'bf']):
        plt.bar([pos + i*width for pos in x], 
                data[f'{algo}_search_time(ms)'], 
                width=width, 
                label=f'{algo.upper()} Search Time')
    
    plt.xticks([pos + width for pos in x], data['pattern_length'])
    plt.title('Algorithm Performance vs Pattern Length (Text Length=100M)')
    plt.xlabel('Pattern Length')
    plt.ylabel('Search Time (ms)')
    plt.legend()
    plt.grid(axis='y')
    plt.savefig('random2.png')
    plt.show()

# Execute plotting functions
plot_fixed_pattern()
plot_fixed_text()