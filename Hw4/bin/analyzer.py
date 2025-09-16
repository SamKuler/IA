from matplotlib import pyplot as plt
import numpy as np
import pandas as pd
import scipy.optimize as curve_fit

import argparse

plt.rcParams.update({'font.family': 'Times New Roman',
                     'font.size': 16,
                     'legend.fontsize': 12,})

argparser = argparse.ArgumentParser()
argparser.add_argument('-f', '--file', help='File name', default='sort_test_result.csv')
args = argparser.parse_args()
df = pd.read_csv(args.file)

sortFunctions = df['Sort Name'].unique()

d_key  = {}
for sortFunction in sortFunctions:
    n = df['Array Size'][df['Sort Name'] == sortFunction]
    t = df['Average Time'][df['Sort Name'] == sortFunction]
    d_key[sortFunction] = (n,t)

def nlognmodel(n, c):
    return c*n*np.log(n)

def n2model(n, c):
    return c*n*n

def nmodel(n, c):
    return c*n

def n3_2model(n, c):
    return c*n**(3/2)

def nlognlognmodel(n, c):
    return c*n*np.log(n)*np.log(n)

def npowermodel(n,c, p):
    return c*n**p


modelList = [nlognmodel, n2model, nmodel, n3_2model, npowermodel]
modelName = ['nlogn', 'n^2', 'n', 'n^(3/2)', 'n^p']

plt.figure(figsize=(12, 6),dpi=300)
plt.xlabel('Array Size (n)')
plt.ylabel('Average Time (us)')
title = 'Sort Algorithm Time Complexity (LogX-LogY)'
plt.title(title)
# plt.xscale('log')
# plt.yscale('log')
xmax=df['Array Size'].max()
# plt.xlim(0, xmax)
plt.ylim(0, np.max(df['Average Time'][df['Array Size'] < xmax]))
for key in d_key:
    plt.plot(d_key[key][0], d_key[key][1], label=key, marker='.')
    best_fit = None
    best_popt = None
    best_Rsquared = 0
    for i in range(len(modelList)):
        if key == 'ShellSort' and modelList[i] != npowermodel:
            continue
        if key != 'ShellSort' and modelList[i] == npowermodel:
            continue
        popt, _ = curve_fit.curve_fit(modelList[i], d_key[key][0], d_key[key][1])
        Rsquared = 1 - np.sum((d_key[key][1] - modelList[i](d_key[key][0], *popt))**2)/np.sum((d_key[key][1] - np.mean(d_key[key][1]))**2)
        if Rsquared > best_Rsquared:
            best_Rsquared = Rsquared
            best_fit = modelList[i]
            best_popt = popt
    print(key, modelName[modelList.index(best_fit)], best_popt, best_Rsquared)
    fit = np.linspace(0, 8e8 if modelName[modelList.index(best_fit)] != 'n^2' else 1e6
                      ,1000)
    plt.plot(fit, best_fit(fit, *best_popt), label=key + ' ' + modelName[modelList.index(best_fit)], linestyle='--')

plt.grid(linestyle='--', linewidth=0.5, alpha=0.5)
plt.legend()
plt.savefig(title + '.png')
plt.show()

