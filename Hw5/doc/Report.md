<div>
<center>
<h1>Seam Carving 实验报告</h1>
</center>
</div>
<div>
<center>
<h5>
Zeng Guanyang 202302156
</h5>
</center>
</div>

本报告是对Seam Carving程序的介绍和报告，主要依据论文为[Avidan S., Shamir A. Seam carving for content-aware image resizing (2007).](http://www.faculty.idc.ac.il/arik/SCWeb/imret/imret.pdf)  
Seam Carving是Content-Aware Image Resizing的一种方法，旨在通过去除图像中不重要的部分来实现图像的缩放，而不会显著影响图像的视觉效果。  
该方法基于能量函数来确定图像中每个像素的重要性，并通过动态规划算法找到最小能量路径，从而实现图像的缩放。  

该方法（缩小）的主要步骤如下：
1. 计算图像的能量函数：使用Sobel算子或其他方法计算图像中每个像素的能量值，能量值越高表示该像素越重要。
2. 找到最小能量路径：使用动态规划算法找到图像中能量值最低的路径，该路径称为Seam。
3. 去除Seam：根据找到的Seam去除图像中的不重要部分，从而实现图像的缩小。

对于放大，主要步骤和缩小类似，但不同之处在于。需要注意的是，在Seam位置进行插入的时候，不能每次只选择一个像素进行插入，否则会导致在同一个Seam处反复插入（由于能量最低），因此需要选择多条Seam进行插入（同样，这里有阈值上限，一般为50%，即单次扩展图像不超过50%，否则会导致图像失真）。
在插入时，使用双线性插值的方法或者其他方法来计算新像素的值。

下面是对算法的详细介绍。
## 1. 能量函数
能量函数用于衡量图像中每个像素的重要性，一般而言，人眼对于边缘和纹理等高频信息更敏感。一般的能量函数可以根据以下公式计算：
$$
E(\textbf{I}) = |\dfrac{\partial}{\partial x}\textbf{I}| + |\dfrac{\partial}{\partial y}\textbf{I}|
$$

其中，$\textbf{I}$表示图像，$\dfrac{\partial}{\partial x}\textbf{I}$和$\dfrac{\partial}{\partial y}\textbf{I}$分别表示图像在$x$和$y$方向的梯度。一般而言，对于RGB图像，需要将其转换为灰度图像，然后计算能量函数。

关于梯度的计算存在多种方法，在程序中我手动实现了Sobel算子用于计算，代码如下
```python
def cal_energy_map(image: np.ndarray, grayscale: bool = False) -> np.ndarray:
    """
    Compute the energy map of an image using the Sobel operator.
    
    :param image: Input image as a NumPy array.
    :param grayscale: If True, compute energy on grayscale image.
    :return: Energy map as a NumPy array.
    """
    if not grayscale:
        image = rgb2gray(image)# Convert to grayscale if not already
    
    energy_x = np.zeros_like(image)
    energy_x[:, 1:-1] = np.abs(image[:, 2:] - image[:, :-2])
    energy_x[:, 0] = np.abs(image[:, 1] - image[:, 0])
    energy_x[:, -1] = np.abs(image[:, -1] - image[:, -2])
    
    energy_y = np.zeros_like(image)
    energy_y[1:-1, :] = np.abs(image[2:, :] - image[:-2, :])
    energy_y[0, :] = np.abs(image[1, :] - image[0, :])
    energy_y[-1, :] = np.abs(image[-1, :] - image[-2, :])

    return energy_x + energy_y
```

## 2. Seam
Seam是指图像中一条连续的像素路径，对于Seam中的一个像素点A，其相邻的像素点只能为A在原图像中3x3的范围内的像素点。可知，对于纵向的Seam来说，原图的每一行只能有一个像素点在Seam中，因此Seam的长度为图像的高度。对于横向的Seam来说，原图的每一列只能有一个像素点在Seam中，因此Seam的长度为图像的宽度。不失一般性，我们就纵向的Seam来考虑，对于横向的Seam，下面的讨论同样适用，此时只需要将相关的图像进行转置即可。  
对于一个$n\times m$的图像$\textbf{I}$（假设各方向坐标从1开始，原点位于左上角），
我们记$s_v=\{(x(i),i)\}_{i=1}^n$，且$\forall i,|x(i)-x(i-1)|\leq 1$，为图像$\textbf{I}$的一条纵向边，其中$x(i)$表示第$i$行的像素点在图像$\textbf{I}$中的横坐标。同时，用$E(\textbf{I}(s_v))$表示这条Seam对应的能量值之和，即
$$
E(\textbf{I}(s_v))=\sum_{i=1}^n E(\textbf{I}(x(i),i))$$
其中，$E(\textbf{I}(x(i),i))$表示图像$\textbf{I}$中像素点$(x(i),i)$的能量值。
为了找到最小的Seam，我们需要构建一条从图像的上边界到下边界的路径，使得路径上的能量值之和最小。  
考虑一个像素点A，如果最优的Seam经过A，那么A下方的三个像素点（或者两个，如果A在边界）中必然有一个像素点B在最优的Seam中，而且必然是能量值最小的那个像素点。  
可以看到，这样的问题具有最优子结构的性质，因此可以使用动态规划来解决。
我们考虑一个‘累计能量’的概念，将图像放置在一个数组中（注意此时坐标轴发生了改变，为计算机中数组对应的轴），并且定义一个二维数组$D$，其中$D(i,j)$表示从图像的上边界到$(i,j)$（此时$i,j$均从0开始）的最小能量值。可知，$D$满足以下条件：
$$
D(i,j)=\begin{cases}
    E(\textbf{I}(i,j)) & i=0 \\
    E(\textbf{I}(i,j))+min\{D(i-1,j),D(i-1,j+1)\} & 0<i<n, j=0 \\
    E(\textbf{I}(i,j))+min\{D(i-1,j-1),D(i-1,j)\} & 0<i<n, j=m-1 \\
    E(\textbf{I}(i,j))+min\{D(i-1,j-1),D(i-1,j),D(i-1,j+1)\} & 0<i<n, 0<j<m-1 \\
\end{cases}
$$
可知，我们通过这种方式得到的累计能量$D$的最后一行中的最小值即为最优的Seam的能量值。
同时，我们可以通过回溯的方法得到最优的Seam。我们从最后一行中找到最小值，然后根据最小值的位置，回溯到上一行，找到能量值最小的像素点，然后继续回溯，直到回溯到第一行。
不过，我们也可以在计算$D$的过程中，记录下每个像素点的前驱像素点，这样在回溯的时候就可以直接得到最优的Seam。下面是找寻单条Seam的代码实现。
```python
def find_single_seam(energy_map: np.ndarray) -> np.ndarray:
    """
    Find the seam with the lowest energy in the energy map.
    
    :param energy_map: Energy map as a NumPy array.
    :return: Indices of the pixels in the seam.
    """
    rows, cols = energy_map.shape
    
    cumulated_energy=energy_map.copy()
    path=np.zeros((rows, cols), dtype=np.int32)
    for i in range(1, rows):
        for j in range(cols):
            left = cumulated_energy[i-1, j-1] if j > 0 else np.inf
            up = cumulated_energy[i-1, j]
            right = cumulated_energy[i-1, j+1] if j < cols - 1 else np.inf
            
            min_energy = min(left, up, right)
            cumulated_energy[i, j] += min_energy
            if min_energy == left:
                path[i, j] = j - 1
            elif min_energy == right:
                path[i, j] = j + 1
            else:
                path[i, j] = j
        
    seam = np.zeros(rows, dtype=np.int32)
    seam[-1] = np.argmin(cumulated_energy[-1])
    for i in range(rows - 2, -1, -1):
        seam[i] = path[i + 1, seam[i + 1]]
    return seam
```
可以看到，计算需要遍历能量图像的每一个像素点，因此时间复杂度为$O(nm)$，其中$n$和$m$分别为图像的高度和宽度。为了加快在Python中的计算速度，可以适用Numba库进行加速，避免使用Python的循环。
此时只需要在函数头前添加如下代码即可。
```python
@nb.njit(nb.int32[:](nb.float32[:,:]), cache=True)
def find_single_seam(energy_map: np.ndarray) -> np.ndarray:
```

如果需要移除多条Seam，需要重复执行`find_single_seam`函数，这将十分耗时。不过，可以注意到，每一次对`energy_map`进行重新计算是不必须的，实际上只需要对包含移除Seam的一个包围盒内部像素进行重新计算即可，这将稍微优化计算速度，不过不影响时间复杂度。

```python
def find_seams(grayscale_image: np.ndarray, num_seams: int,energy_mask: Optional[np.ndarray]=None) -> np.ndarray:
    """
    Find multiple seams with the lowest energy in the energy map.
    
    :param grayscale_image: Grayscale image as a NumPy array.
    :param energy_mask: Energy mask as a NumPy array.
    :param num_seams: Number of seams to find.
    :return: seams mask as a NumPy array of shape (rows, cols).
    """
    rows,cols = grayscale_image.shape
    seams_mask = np.zeros((rows, cols), dtype=bool)# Create a mask to mark the seams
    rows_arange = np.arange(rows)# Create an array of row indices to avoid repeated calls to np.arange
    index_map = np.broadcast_to(np.arange(cols), (rows, cols))
    # Save current index for correctly remapping seams after removing them
    energy_map = cal_energy_map(grayscale_image)
    if energy_mask is not None:
        energy_map += energy_mask
    
    if num_seams==1:
        single_seam = find_single_seam(energy_map)
        seams_mask[rows_arange, index_map[rows_arange, single_seam]] = True
        return seams_mask

    for _ in trange(num_seams):
        # Find the first seam
        single_seam = find_single_seam(energy_map)
        seams_mask[rows_arange, index_map[rows_arange, single_seam]] = True

        # Update related information
        single_seam_mask = seam2seams(single_seam, energy_map.shape)
        grayscale_image = remove_by_seams(grayscale_image, single_seam_mask,1)
        index_map = remove_by_seams(index_map, single_seam_mask,1)
        if energy_mask is not None:
            energy_mask = remove_by_seams(energy_mask, single_seam_mask,1)

        # Update the energy map based on the seam
        #1 Find boundaries of the seam
        cur_rows,cur_cols = energy_map.shape
        left = max(0, np.min(single_seam) - 1)
        right = min(cur_cols, np.max(single_seam) + 1)
        # Extend the boundaries again to ensure pixels in the boundaries are enough to update the energy map
        left_extd = 1 if left > 0 else 0
        right_extd = 1 if right < cur_cols - 1 else 0
        #2 Split the energy map and calculate the energy map of the middle block      
        mid_block = grayscale_image[:, left - left_extd : right + right_extd]
        _, mid_block_col = mid_block.shape
        mid_energy = cal_energy_map(mid_block)[:, left_extd : mid_block_col - right_extd]
        #3 Update the energy map
        if energy_mask is not None:
            mid_energy += energy_mask[:, left:right]
        energy_map = np.hstack((energy_map[:, :left], mid_energy, energy_map[:, right + 1 :]))

    return seams_mask
```
注意这里我为了在后续移除或者插入Seam时更加方便使其返回了`seam_mask`，标志了图像中要移除的位置点。

## 3. 移除Seam
在2的基础上，我们可以得到要移除的`seam_mask`，并且基于此对Seam进行移除。利用NumPy的布尔索引机制，我们可以很方便地对图像进行移除，再进行reshape即可。
```python
#用于内部调用，默认为Vertical Seam
def remove_by_seams(image: np.ndarray, seam_mask:np.ndarray,seam_num:Optional[int]=None) -> np.ndarray:
    """
    Remove seams from the image.
    
    :param image: Input image as a NumPy array.
    :param seam_mask: Mask of seams as a NumPy array.
    :param seam_num: Number of seams to remove. If None, it will be calculated from the seam mask.
    :return: Image with the seams removed.
    """
    if seam_num is None:
        seam_num = np.count_nonzero(seam_mask[0])
    if image.ndim == 2:
        removed = image[~seam_mask].reshape(image.shape[0], image.shape[1] - seam_num)
    else:
        seam_mask = np.broadcast_to(seam_mask[:, :, np.newaxis], image.shape)
        removed = image[~seam_mask].reshape(image.shape[0], image.shape[1] - seam_num, image.shape[2])
    return removed

#用于最后实现的功能
def reduce_image_width(image: np.ndarray, dst_width: int, energy_mask: Optional[np.ndarray] = None) -> np.ndarray:
    """
    Reduce the width of an image using seam carving.
    
    :param image: Input image as a NumPy array.
    :param dst_width: Desired width of the output image.
    :param energy_mask: Energy mask as a NumPy array.
    :return: Resized image as a NumPy array.
    """
    assert image.ndim in [2, 3], "Image must be either grayscale or RGB/RGBA."
    assert dst_width < image.shape[1], "Destination width must be less than the original width."
    if image.ndim == 2:
        grayscale_image = image
        dst_shape = (image.shape[0], dst_width)
    else:
        grayscale_image = rgb2gray(image)
        dst_shape = (image.shape[0], dst_width, image.shape[2])

    remaining_mask = ~find_seams(grayscale_image, image.shape[1] - dst_width,energy_mask)
    resized_image = image[remaining_mask].reshape(dst_shape)
    if energy_mask is not None:
        energy_mask = energy_mask[remaining_mask].reshape(dst_shape[:2])
    
    return resized_image, energy_mask
```
对于移除Horizontal Seam，只需要将`image`进行转置（如果有`energy_mask`也需要同步进行转置）再调用`reduce_image_width`即可，具体实现为代码中`reduce_image_height`函数，此处不再赘述。

## 4. 插入Seam
插入Seam的过程与移除Seam类似，不过需要注意的是，在插入时一般对多条Seam进行插入。
插入的新像素点的值可以通过线性插值的方法来计算。
```python
@nb.njit(cache=True)
def insert_by_seams(image: np.ndarray, seam_mask:np.ndarray,seam_num:Optional[int]=None) -> np.ndarray:
    """
    Insert seams into the image.
    
    :param image: Input image as a NumPy array.
    :param seam_mask: Mask of seams as a NumPy array.
    :param seam_num: Number of seams to insert. If None, it will be calculated from the seam mask.
    :return: Image with the seams inserted.
    """
    if seam_num is None:
        added = np.count_nonzero(seam_mask[0])
    else:
        added = seam_num
    if image.ndim == 2:
        inserted = np.empty((image.shape[0], image.shape[1] + added), dtype=image.dtype)
    else:
        inserted = np.empty((image.shape[0], image.shape[1] + added, image.shape[2]), dtype=image.dtype)
    rows, cols = image.shape[:2]
    for i in range(rows):
        inserted_num = 0
        for j in range(cols):
            if seam_mask[i, j]:
                # Linear interpolation
                left = image[i, max(0, j - 1)]
                right = image[i, j]
                inserted[i, j + inserted_num] = (left + right) / 2
                inserted_num += 1
            inserted[i, j + inserted_num] = image[i, j]

    return inserted
```

在插入的过程中，我们需要注意之前提到的阈值问题，对于每次扩展图片的一般不超过50%。
```python
def expand_image_width(image: np.ndarray, dst_width: int,
                    energy_mask: Optional[np.ndarray] = None,gap:float=0.5) -> np.ndarray:
    """
    Expand an image width by seams

    :param image: Input image as a NumPy array.
    :param dst_width: Desired width of the output image.
    :param energy_mask: Energy mask as a NumPy array.
    :param gap: Each enlargement loop will insert at most gap*width seams
    :return: Expanded image as a NumPy array
    """
    assert image.ndim in [2, 3], "Image must be either grayscale or RGB/RGBA."
    assert dst_width > image.shape[1], "Destination width must be greater than the original width."
    
    expanded = image.copy()

    while expanded.shape[1] < dst_width:
        num_seams = min(max(1, round(expanded.shape[1]* gap)), dst_width - expanded.shape[1])
        #Ensure the num_seams is not too large
        grayscale_image = rgb2gray(expanded) if expanded.ndim == 3 else expanded
        seams_mask = find_seams(grayscale_image, num_seams, energy_mask)
        expanded = insert_by_seams(expanded, seams_mask,num_seams)
        if energy_mask is not None:
            energy_mask = insert_by_seams(energy_mask, seams_mask,num_seams)
    
    return expanded, energy_mask
```

## 5. Resizing
在同时对图像的列和行进行缩减时，我们需要考虑选取合适的顺序来移除这些Seams。  
我在代码中提供了四种方式，分别是行优先（`rows`）、列优先（`cols`）、交替（`alternate`）和贪心（`greedy`）。
1. 行优先和列优先的方式比较简单，先对优先的方向进行缩减，然后对另一个方向进行缩减。  
2. 交替的方式是对列缩减一条Seam，然后对行缩减一条Seam，然后再对列缩减一条Seam，依此交替进行。 
3. 贪心的方式是计算行、列移除能量最小的Seam对应的能量值，选择能量值最小的方向进行缩减，一方达到目标大小后则只对另一方向进行缩减。不过这样缩减并非是最优的。在论文中提到使用动态规划计算Transport Map T来实现最优，不过我认为时间复杂度过高，在此没有实现。  
```python
#前三种实现是平凡的，因此这里只列出贪心的实现
def greedy_resize(image: np.ndarray, dst_shape: tuple, energy_mask: Optional[np.ndarray] = None) -> np.ndarray:
    """
    Resize an image using greedy seam direction selection (minimum energy) at each step.
    Not available for expanding image.
    
    :param image: Input image as a NumPy array
    :param dst_shape: Desired shape (rows, cols)
    :param energy_mask: Energy mask as a NumPy array
    :return: Resized image
    """
    assert image.ndim in [2, 3], "Image must be either grayscale or RGB/RGBA."
    assert len(dst_shape) == 2, "Destination shape must be a tuple of (rows, cols)."
    dst_shape = (round(dst_shape[0]), round(dst_shape[1]))
    assert dst_shape[0] <= image.shape[0], "Destination height must be less than the original height."
    assert dst_shape[1] <= image.shape[1], "Destination width must be less than the original width."
    
    resized_image = image.copy()
    cur_mask = energy_mask.copy() if energy_mask is not None else None
    pbar = trange(abs(resized_image.shape[0] - dst_shape[0]) + abs(resized_image.shape[1] - dst_shape[1]),
    desc="Resizing")
    pbar.refresh()
    while (resized_image.shape[0] != dst_shape[0]) or (resized_image.shape[1] != dst_shape[1]):
        h_energy = float('inf')#Horizontal Seam Energy
        v_energy = float('inf')#Vertical Seam Energy
        
        # Consider vertical seam (width change) if needed
        if resized_image.shape[1] != dst_shape[1]:
            gray = rgb2gray(resized_image) if resized_image.ndim == 3 else resized_image
            energy_map_v = cal_energy_map(gray)
            if cur_mask is not None:
                energy_map_v += cur_mask
            v_seam = find_single_seam(energy_map_v)
            
            # Get minimum cumulative energy for this seam
            v_energy = energy_map_v[-1, v_seam[-1]]
        
        # Consider horizontal seam (height change) if needed
        if resized_image.shape[0] != dst_shape[0]:
            transposed = transpose_image(resized_image)
            trans_mask = transpose_image(cur_mask) if cur_mask is not None else None
            gray_t = rgb2gray(transposed) if transposed.ndim == 3 else transposed
            energy_map_h = cal_energy_map(gray_t)
            if trans_mask is not None:
                energy_map_h += trans_mask
            h_seam = find_single_seam(energy_map_h)
            
            # Get minimum cumulative energy for this seam
            h_energy = energy_map_h[-1, h_seam[-1]]
        
        # Choose the direction with the minimum energy seam
        if (h_energy < v_energy and resized_image.shape[0] != dst_shape[0])
            or resized_image.shape[1] == dst_shape[1]:
            # Remove horizontal seam (change height)
            resized_image = transpose_image(resized_image)
            resized_image = remove_by_seams(resized_image, seam2seams(h_seam, resized_image.shape), 1)
            resized_image = transpose_image(resized_image)
            if cur_mask is not None:
                cur_mask = transpose_image(cur_mask)
                cur_mask = remove_by_seams(cur_mask, seam2seams(h_seam, resized_image.shape), 1)
                cur_mask = transpose_image(cur_mask)
        elif resized_image.shape[1] != dst_shape[1]:
            # Remove vertical seam (change width)
            resized_image = remove_by_seams(resized_image, seam2seams(v_seam, resized_image.shape), 1)
            if cur_mask is not None:
                cur_mask = remove_by_seams(cur_mask, seam2seams(v_seam, resized_image.shape), 1)
            
        pbar.update(1)
        pbar.refresh()

    return resized_image
```

## 6. Object Removal
Seam Carving除了Resizing之外的应用还有物体移除。通过对能量函数进行修改，我们可以实现在每次寻找某条Seam的时候包含或者避免对应遮罩的像素点。这部分内容不在算法设计与分析基础课程的作业中进行实现，另外在数字图像处理课对应的作业中实现该功能。此处不进行阐述。

## 7. 性能
Seam Carving由于需要对于每个像素点进行能量计算，对应时间复杂度为$O(nm)$，此外在每次插入和移除Seam时图像长宽也会改变，因此对于将$n\times m$的图像缩放到$n'\times m'$的图像，时间为
$$
T=\sum_{i=n}^{n'}O(im)+\sum_{j=m}^{m'}O(n'j)
$$
如果$n',m'$和$n,m$相差不大，则近似的时间复杂度为$O((|m'-m|+|n'-n|)*nm)$  
在实际的实现中，由于Python中循环的低效，我使用了NumPy和Numba对操作进行加速。

## 8. 执行效果

下面是对一张图片进行Seam Carving的效果图，上为原图，下为缩小后的图像。  
<center>原图，尺寸为（2048，1042）（宽，高）</center>

![img](fig1.jpg)

<center>处理后，尺寸为（1600，800）（宽，高）</center>

![img2](fig1_resized.jpg) 

耗时为9.851546s  

下面是对一张图片进行Seam Carving的效果图，上为原图，下为放大后的图像。  
<center>原图，尺寸为（1300，800）（宽，高）</center>    

![img3](fig12.jpg)  

<center>处理后，尺寸为（1600，1200）（宽，高）</center>

![img4](fig12_resized.jpg)  

耗时为8.445970s  

中间结果展示  
<center>原图，尺寸为（430，300）（宽，高）</center>

![img5](fig2.png)  

<center>能量图，尺寸为（430，300）（宽，高）</center>

![img6](fig2_energy.png)

<center>Seam图，尺寸为（430，300）（宽，高）</center>

![img7](fig2_seams.png)

<center>处理后，尺寸为（300，300）（宽，高）</center>

![img8](fig2_resized.png)  

时间为0.239649s

## 9. 测试环境
```
OS: Ubuntu 24.04.2 LTS x86_64 
Kernel: 6.11.0-21-generic 
CPU: 12th Gen Intel i7-12700H (20) @ 4.600GHz 
Memory: 31775MiB 
Python: 3.12.9
Libraries: numpy, numba, matplotlib, tqdm, PIL, re, time, typing
```