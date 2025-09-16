#!/usr/bin/env python3
import matplotlib.pyplot as plt
import numpy as np
import os
import argparse

plt.rcParams.update({'font.family': 'times new roman'})

# Generate random points
def generate_points(num,xrange,yrange):
    x = np.random.uniform(xrange[0],xrange[1],num)
    y = np.random.uniform(yrange[0],yrange[1],num)
    return np.column_stack((x,y))


# Plot points
def plot_points(points, show=False,save=False,saveFilename='points.png',ipc=False):
    if not show and not save:
        return
    plt.figure(figsize=(12,8),dpi=300)
    plt.scatter(points[:,0],points[:,1],s=1)
    plt.xlabel('x')
    plt.ylabel('y')
    plt.title('Random points')
    if save:
        path=os.path.dirname(os.path.abspath(__file__))
        if not os.path.exists(path+'/plots'):
            os.makedirs(path+'/plots')
        plt.savefig(path+'/plots/'+saveFilename)
        if not ipc:
            print('Plot saved in plots folder')
    if show:
        plt.show()


# Save points
def save_points(points, filename,ipc=False):
    path=os.path.dirname(os.path.abspath(__file__))
    if not os.path.exists(path+'/data'):
        os.makedirs(path+'/data')
    np.savetxt(path+'/data/'+filename,points,delimiter=' ',fmt='%f')
    if not ipc:
        print('Points generated and saved in data folder')
    else :
        print(path+'/data/'+filename)

if __name__ == '__main__':
    parser = argparse.ArgumentParser(description='Generate random points')
    parser.add_argument('-n','--num', type=int, default=10000, help='number of points')
    parser.add_argument('-x','--xrange', type=int, nargs=2, default=[-1000000000,1000000000], help='range of x',metavar=('MIN','MAX'))
    parser.add_argument('-y','--yrange', type=int, nargs=2, default=[-1000000000,1000000000], help='range of y',metavar=('MIN','MAX'))
    parser.add_argument('-f','--filename', type=str, default='points-$(num)-$(xrange)-$(yrange).txt', help='filename to save points in data folder')
    parser.add_argument('--plot-show', action='store_true', help='show plot points')
    parser.add_argument('--plot-save', action='store_true', help='save plot points figure')
    parser.add_argument('--ipc', action='store_true', help='Only print the output filename when called from another script')
    args = parser.parse_args()
    points = generate_points(args.num,args.xrange,args.yrange)
    if args.filename == ('points-$(num)-$(xrange)-$(yrange).txt'):
        args.filename = 'points-'+str(args.num)+'-['+str(args.xrange[0])+','+str(args.xrange[1])+']-['+str(args.yrange[0])+','+str(args.yrange[1])+'].txt'    
    save_points(points, args.filename,args.ipc)
    plot_points(points, args.plot_show,args.plot_save,args.filename.replace('.txt','.png'),args.ipc)