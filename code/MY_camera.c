#include "MY_camera.h"

uint8 my_camera_gray[MT9V03X_H][MT9V03X_W];
uint8 my_camera_binary[MT9V03X_H][MT9V03X_W];


//-----------------------------------大津法变量-----------------------------------------
#define GrayScale 256
#define grayscale 256
uint16 hist[GrayScale];             //灰度值像素点的数量，数值存放，直方图
float P[GrayScale] = {0};           //每个灰度级出现的概率
float PK[GrayScale] = {0};          //概率累计和
float MK[GrayScale] = {0};          //灰度值累加平均值
uint8 img_threshold;                //大津法计算的阈值
float imgsize;                      //图像像素总量
//-----------------------------------大津法变量-----------------------------------------
uint8 Ostu(uint8 index[MT9V03X_H][MT9V03X_W])
{
    uint8 threshold;
    imgsize = MT9V03X_H * MT9V03X_W;
    uint8 images_value_temp;            //中间变量暂时存储

    float sumPK = 0;                         //概率累计和 中间暂存变量
    float sumMK = 0;                         //灰度值累加平均值 中间暂存变量
    float var = 0;
    float vartemp = 0;

    //清零
    for(uint16 i = 0; i < GrayScale; i++)
    {
        hist[i] = 0;
        P[i] = 0;
        PK[i] = 0;
        MK[i] = 0;
    }

    //计算直方图
    for(uint8 i = 0; i < MT9V03X_H; i++)
    {
        for(uint8 j = 0; j < MT9V03X_W; j++)
            {
                images_value_temp = index[i][j];
                hist[images_value_temp]++;      //每个灰度值出现的次数
            }
    }

    //求类间方差
    for(uint16 i = 0; i < GrayScale;i++)
    {
        P[i] = hist[i] / imgsize;           //每个灰度级出现的概率
       PK[i] = sumPK + P[i];                //概率累计和
       sumPK = PK[i];                       //概率累计和 中间暂存变量
        MK[i] = sumMK + i * P[i];           //按照权重算平均值
        sumMK = MK[i];                      //算到最后得出结果
    }

    //求解最大类间方差下的阈值
    for(uint8 i = 5;i < 245; i++)
    {
        vartemp = ((MK[GrayScale - 1] * PK[i] - MK[i]) * (MK[GrayScale - 1] * PK[i] - MK[i])) / (PK[i] * (1 - PK[i]));
        if(vartemp > var)
        {
            var = vartemp;
            threshold = i;      //最大类间方差下的阈值
        }
    }
    return threshold;
}

//函数功能：根据图像阈值将图像分段进行二值化
//输入参数：二值化阈值
//输出参数：无
//备注：将图像二值化后存到my_camera_binary数组中
//可根据实际图像修改各分段的阈值
void set_image_binary(uint8 threshold)
{
    uint8 temp_value;     //图像的灰度值
    for(uint8 i = 0; i < 40; i++)
     {
            for(uint8 j = 0; j < MT9V03X_W; j++)
            {
                temp_value = my_camera_gray[i][j];
                if(temp_value < threshold + 10)
                {
                    my_camera_binary[i][j] = 0;
                }
                else
                {
                    my_camera_binary[i][j] = 255;
                }
            }
     }
     for(uint8 i = 40;i < MT9V03X_H;i++)
     {
         for(uint8 j = 0;j < MT9V03X_W; j++)
         {
             temp_value = my_camera_gray[i][j];
             if(temp_value < threshold)
             {
                 my_camera_binary[i][j] = 0;
             }
             else
             {
                 my_camera_binary[i][j] = 255;
             }
         }
     }
}

//扫描第y行，把每段白色区间存到runs，返回白段数量
// static uint8 fine_white_runs(uint8 y,WhiteRun runs[CAMERA_MAX_WHITE_RUNS])
// {
//     uint16 x = 0;
//     uint8 count = 0;

//     if(y >= MT9V03X_H)
//     {
//         return 0;
//     }

//     while(x < MT9V03X_W)
//     {
//         if(my_camera_binary[y][x] != 255)
//         {
//             x++;
//             continue;
//         }

//         runs[count].left = (uint8) x;
//         //沿着这一段往右走，直到碰到黑点或右边界
//         while(x < MT9V03X_W && my_camera_binary[y][x] == 255)
//         {
//             x++;
//         }
//         runs[count].right = (uint8) (x-1);
//         count ++;
//     }

//     return count;
//   }


//0表示还没有编号，白块编号从1开始
static uint16 region_parent[CAMERA_MAX_REGIONS + 1];
WhiteRegion camera_regions[CAMERA_MAX_REGIONS + 1];

//顺着编号的关系，找到这个白块现在的代表编号
static uint16 region_root(uint16 label)
{
    while(region_parent[label] != label)
    {
        region_parent[label] = region_parent[region_parent[label]];
        label = region_parent[label];
    }
    return label;
}
//两块相连时，合并他们的面积和边界，返回合并后的编号
//在两块白区已经被发现相连之后调用的。它给合并后的白区留一个代表编号，
//把两块的白像素数量加起来，再更新整块白区的上下左右边界。返回值就是合并后的代表编号。
static uint16 merge_region(uint16 a,uint16 b)
{
    a = region_root(a);
    b = region_root(b);
    if(a ==b ) return a;    //已经合并过，面积只算一次

    if(camera_regions[a].area < camera_regions[b].area)
    {
        uint16 temp = a;
        a = b;
        b = temp;
    }

    region_parent[b] = a;
    WhiteRegion *keep = &camera_regions[a];
    const  WhiteRegion *other = &camera_regions[b];

    keep->area += other->area;
    if(other->left < keep->left)       keep->left = other->left;
    if(other->right > keep->right)       keep->right = other->right;
    if(other->top < keep->top)         keep->top = other->top;
    if(other->bottom > keep->bottom)         keep->bottom = other->bottom;
    return a;
}
uint16 camera_find_regions(void)
{
    static WhiteRun runs[2][CAMERA_MAX_WHITE_RUNS];
    static uint16 labels[2][CAMERA_MAX_WHITE_RUNS];
    uint8 previous_count = 0;
    uint16 label_count = 0;

    for(uint8 y = 0;y < MT9V03X_H;++y)
    {
        //两个数组槽轮流使用，分别保存当前行和上一行
        uint8 current = y % 2;
        uint8 previous = 1 - current;
        uint8 count = fine_white_runs(y,runs[current]);
        uint8 first = 0;

        for(uint8 i = 0;i < count;++i)
        {
           WhiteRun run = runs[current][i];
           uint16 label = 0;

           //跳过上一行里离当前白段太远的左侧白段
           while(first < previous_count &&
                  runs[previous][first].right + 1 < run.left)
           {
               ++first;
           }

           //端点相差一列也算接上。所有接上的白段都要处理
           for(uint8 j = first;j < previous_count &&
               runs[previous][j].left <= run.right + 1;++j)
           {
               uint16 other = labels[previous][j];
               if(label == 0)      label = region_root(other);
               else                label = merge_region(label,other);
           }

           if(label == 0)
           {
               //没接上上一行的任何白段，创建一个新编号
               label = ++label_count;
               region_parent[label] = label;
               camera_regions[label] =
                       (WhiteRegion){0,run.left,run.right,y,y};
           }

           labels[current][i] = label;

           //当前白段只加一次，即使它同时接上了好几个白块
           WhiteRegion *region = &camera_regions[label];
           region->area += (uint16)(run.right - run.left + 1);
           if(run.left < region->left)     region->left = run.left;
           if(run.right > region->right)   region->right = run.right;
           region->bottom = y;
        }

        previous_count = count;
    }

    //只输出每块的代表，把结果紧挨着放到数组里面
    uint16 result_count = 0;
    for(uint16 i = 1;i <= label_count;++i)
    {
        if(region_parent[i] == i)
            camera_regions[result_count++] = camera_regions[i];
    }
    return result_count;
}


uint8 camera_is_gate_body(const WhiteRegion *r)
{
    int width = r->right - r->left + 1;
    int height = r->bottom - r->top + 1;

    if (width < 8 || height < 8 || width > 2 * height || height > 4 * width)
        return 0;

    int inner_left = r->left + width / 4;
    int inner_right = r->right - width / 4;
    int middle_start = r->top + height / 4;
    int middle_end = r->top + 3 * height / 4;
    int inner_width = inner_right - inner_left + 1;
    int open_rows = 0;

    // 在外框中段，找两边有白点、中间大部分是黑色的行
    for (int y = middle_start; y < middle_end; ++y)
    {
        uint8 left_white = 0, right_white = 0;
        int middle_white = 0;

        for (int x = r->left; x <= r->right; ++x)
        {
            if (my_camera_binary[y][x] != 255) continue;

            if (x < inner_left) left_white = 1;
            else if (x > inner_right) right_white = 1;
            else ++middle_white;
        }

        if (left_white && right_white && 3 * middle_white <= inner_width)
            ++open_rows;
    }

    if (3 * open_rows < 2 * (middle_end - middle_start))
        return 0;

    // 在外框下三分之一逐列找白底板，每列最多记一次
    int base_start = r->top + 2 * height / 3;
    int base_columns = 0;

    for (int x = inner_left; x <= inner_right; ++x)
    {
        for (int y = base_start; y <= r->bottom; ++y)
        {
            if (my_camera_binary[y][x] == 255)
            {
                ++base_columns;
                break;
            }
        }
    }

    return 10 * base_columns >= 7 * inner_width;
}


// 返回白带的平均厚度，单位是 0.1 行。找不到就返回 0。
static int camera_white_band_height(int x0, int x1, int y0, int y1)
{
    int columns = 0, white_pixels = 0;
    int best_columns = 0, best_pixels = 0;
    int previous_x = x0 - 4;
    int previous_top = 0, previous_bottom = 0;

    for (int x = x0; x <= x1; ++x)
    {
        int run_start = y0;
        int top = y0, thickness = 0;

        // 取这一列最长的连续白段
        for (int y = y0; y <= y1; ++y)
        {
            if (my_camera_binary[y][x] != 255)
                run_start = y + 1;
            else if (y - run_start + 1 > thickness)
            {
                top = run_start;
                thickness = y - run_start + 1;
            }
        }

        if (thickness == 0) continue;

        int bottom = top + thickness - 1;
        int step = x - previous_x;

        // 允许空两列，也允许白带在相邻列上下移动
        if (step > 3 || top > previous_bottom + step ||
            bottom < previous_top - step)
        {
            columns = 0;
            white_pixels = 0;
        }

        ++columns;
        white_pixels += thickness;
        previous_x = x;
        previous_top = top;
        previous_bottom = bottom;

        if (columns > best_columns)
        {
            best_columns = columns;
            best_pixels = white_pixels;
        }
    }

    if (10 * best_columns < 7 * (x1 - x0 + 1))
        return 0;

    return 10 * best_pixels / best_columns;
}

uint8 camera_has_gate_beam(const WhiteRegion *r)
{
    int width = r->right - r->left + 1;
    int height = r->bottom - r->top + 1;
    int x0 = r->left + width / 4;
    int x1 = r->right - width / 4;
    int margin = height / 6 + 2;
    int beam_start = r->top - margin;
    int beam_end = r->top + margin;
    int base_start = r->top + 2 * height / 3;

    if (beam_start < 0) beam_start = 0;

    int beam = camera_white_band_height(x0, x1, beam_start, beam_end);
    if (beam == 0) return 0;

    int base = camera_white_band_height(x0, x1, base_start, r->bottom);
    return base > beam;
}


GateCenter camera_gate_center(const WhiteRegion *r)
{
    GateCenter center;

    center.x = (r->left + r->right) / 2;
    center.y = (r->top + r->bottom) / 2;

    return center;
}



uint8 my_camera_init(void)
{
    uint8 status = mt9v03x_init();
    return status;
}




