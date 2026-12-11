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

//扫描第y行，把每段，把每段白色区间存到runs，返回白段数量
static uint8 fine_white_runs(uint8 y,WhiteRun runs[CAMERA_MAX_WHITE_RUNS])
{
    uint16 x = 0;
    uint8 count = 0;

    if(y >= MT9V03X_H)
    {
        return 0;
    }

    while(x < MT9V03X_W)
    {
        if(my_camera_binary[y][x] != 255)
        {
            x++;
            continue;
        }

        runs[count].left = (uint8) x;
        //沿着这一段往右走，直到碰到黑点或右边界
        while(x < MT9V03X_W && my_camera_binary[y][x] == 255)
        {
            x++;
        }
        runs[count].right = (uint8) (x-1);
        count ++;
    }

    return count;
  }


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
static uint16 merge_region(uint16 a,uint16 b)
{
    a = region_root(a);
    b = region_root(b);
    if(a ==b ) return a;    //已经合并过，面积只算一次

    if(camera_regions[a].area < camera_regions[b].region)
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
    if(other->buttom > keep->buttom)         keep->buttom = other->buttom;
    return a;
}





uint8 my_camera_init(void)
{
    uint8 status = mt9v03x_init();
    return status;
}




