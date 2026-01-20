#include "inf_DS1302Z.h"

//微秒延时函数
void Inf_Delay_us(uint32_t us)
{
    uint32_t start = DWT->CYCCNT;
    uint32_t cycles = us * (HAL_RCC_GetHCLKFreq() / 1000000);
    while ((DWT->CYCCNT - start) < cycles);
}

//读取一个寄存器
uint8_t Inf_DS1302Z_Read_Byte(uint8_t reg_addr)
{
    reg_addr |= 0x01; //最低位置1 表示读操作

    uint8_t data = 0;
    //1 初始化引脚
    DS_RST_L;
    DS_CLK_L;

    //2 拉高RST引脚 准备发送指令
    DS_RST_H;
    Inf_Delay_us(5);

    //3 发送寄存器地址
    for(int i = 0; i < 8; i++)
    {
        if(reg_addr & (1 << i))
        {
            DS_IO_H;
        }
        else
        {
            DS_IO_L;
        }
        DS_CLK_H;
        Inf_Delay_us(1);

        //准备发送下一次
        DS_CLK_L;
    }

    //4 读取寄存器数据
    DS_IO_H; //释放IO总线
    for(int i = 0; i < 8; i++)
    {
        data |= (DS_IO_READ << i);

        if(i < 7)
        {
            DS_CLK_H;
            DS_CLK_L;
        } 
    }

    //5 结束通信
    DS_RST_L;

    return data;
}

//写入一个寄存器
void Inf_DS1302Z_Write_Byte(uint8_t reg_addr, uint8_t reg_data)
{
    //确认指令
    reg_addr &= (0xfe); //最低位置0 表示写操作

    //1 初始化引脚
    DS_RST_L;
    DS_CLK_L;

    //2 拉高RST引脚 准备发送指令
    DS_RST_H;
    Inf_Delay_us(5);

    //3 发送寄存器地址
    for(int i = 0; i < 8; i++)
    {
        if(reg_addr & (1 << i))
        {
            DS_IO_H;
        }
        else
        {
            DS_IO_L;
        }

        DS_CLK_H;
        Inf_Delay_us(1);
        DS_CLK_L;
    }

    //5 准备写数据
    for(int i = 0; i < 8; i++)
    {
        if(reg_data & (1 << i))
        {
            DS_IO_H;
        }
        else
        {
            DS_IO_L;
        }

        DS_CLK_H;
        Inf_Delay_us(1);
        DS_CLK_L;
    }

    //6 结束通信
    DS_RST_L;
}

