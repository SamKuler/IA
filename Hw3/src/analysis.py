#!/usr/bin/env python3
import numpy as np
import matplotlib.pyplot as plt
import pandas as pd
import argparse
import math
from scipy.optimize import curve_fit
import os

plt.rcParams.update({'font.family': 'Times New Roman'})
plt.rcParams.update({'font.size': 16})

def On2_pred(x,a):
    return a*x**2

def Onlogn_pred(x,a):
    return a*x*np.log2(x)

if __name__ == '__main__':
    parser = argparse.ArgumentParser(description='Analyze algorithms output')
    parser.add_argument('filename', type=str, help='filename of the algorithms output')

    args = parser.parse_args()
    data = pd.read_csv(args.filename)
    filename = args.filename.split('/')[-1]

    
    bf = data[data['Algorithm']=='Brute Force'].sort_values(by='Num')
    dc = data[data['Algorithm']=='Divide and Conquer'].sort_values(by='Num')
    print(bf)
    print(dc)


    tot=bf.shape[0]
    path=os.path.dirname(os.path.abspath(__file__))
    if not os.path.exists(path+'/plots'):
        os.makedirs(path+'/plots')
    nrange = np.linspace(1,bf.iloc[-1]['Num'],10000)
    popt, pcov = curve_fit(On2_pred, bf['Num'], bf['Average Time'])
    n2 = popt[0]
    popt, pcov = curve_fit(Onlogn_pred, dc['Num'], dc['Average Time'])
    nlogn = popt[0]
    print(f"{n2=}")
    print(f"{nlogn=}")

    #Fit
    On2_fit = On2_pred(bf['Num'], n2)
    Onlogn_fit = Onlogn_pred(dc['Num'], nlogn)

    On2_residuals = bf['Average Time'] - On2_fit
    Onlogn_residuals = dc['Average Time'] - Onlogn_fit

    On2_mse = np.sum(On2_residuals**2)
    Onlogn_mse = np.sum(Onlogn_residuals**2)
    # R^2
    On2_r2 = 1 - On2_mse / np.sum((bf['Average Time'] - bf['Average Time'].mean())**2)
    Onlogn_r2 = 1 - Onlogn_mse / np.sum((dc['Average Time'] - dc['Average Time'].mean())**2)
    print(f"{On2_r2=}")
    print(f"{Onlogn_r2=}")


    # n2=0.0000038
    # nlogn=0.00020
    # Separate Plot
    plt.figure(figsize=(12,6),dpi=300)
    plt.clf()
    plt.plot(bf['Num'],bf['Average Time'],label='Brute Force',color='red',marker='.')
    plt.plot(nrange,On2_pred(nrange,n2),label='O(n^2)',color='green',linestyle='--')
    plt.xlabel('n')
    plt.ylabel('Time (ms)')
    plt.title('Brute Force')
    plt.legend()
    plt.grid()
    plt.savefig(path+'/plots/'+filename.split('.')[0]+'-bf.png')
    # plt.pause(3)

    plt.figure(figsize=(12,6),dpi=300)
    plt.clf()
    plt.plot(dc['Num'],dc['Average Time'],label='Divide and Conquer',color='blue',marker='.')
    plt.plot(nrange,Onlogn_pred(nrange,nlogn),label='O(nlogn)',color='purple',linestyle='--')
    plt.xlabel('n')
    plt.ylabel('Time (ms)')
    plt.title('Divide and Conquer')
    plt.legend()
    plt.grid()
    plt.savefig(path+'/plots/'+filename.split('.')[0]+'-dc.png')
    # plt.pause(3)

    # Compare Plot
    for i in range(math.ceil(tot/10)):
        end = (i+1)*10
        if end>tot:
            end=tot
        plt.figure(figsize=(12,6),dpi=300)
        plt.clf()
        plt.plot(bf['Num'][:end],bf['Average Time'][:end],label='Brute Force',color='red',marker='.')
        plt.plot(dc['Num'][:end],dc['Average Time'][:end],label='Divide and Conquer',color='blue',marker='.')
        nrange = np.linspace(1,bf['Num'][:end].iloc[-1],10000)
        plt.plot(nrange,On2_pred(nrange,n2),label='O(n^2)',color='green',linestyle='--')
        plt.plot(nrange,Onlogn_pred(nrange,nlogn),label='O(nlogn)',color='purple',linestyle='--')
        plt.xlabel('n')
        plt.ylabel('Time (ms)')
        plt.title('Brute Force vs Divide and Conquer with first '+str(end)+' points')
        plt.legend()
        plt.grid()
        plt.savefig(path+'/plots/'+filename.split('.')[0]+'-'+str(i)+'.png')
        # plt.pause(3)

    

    plt.show()