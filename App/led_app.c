#include "led_app.h"

uint8_t ucled[8] = {1, 1, 1, 1, 1, 1, 1, 1};  // 全灭

/**
 * @description: led锁存
 * @return {*}
 */
void led_systeminit(void)
{
    // 1. 初始化GPIOC的高8位（PC8~PC15）为高电平
    GPIOC->ODR |= 0xff00;  
    // 2. 对PD2引脚产生一个"高电平脉冲"（先置高，再置低）
    GPIOD->BSRR |= 0x01<<2;  // PD2置高（BSRR寄存器：置位操作）
    GPIOD->BRR |= 0x01<<2;   // PD2置低（BRR寄存器：复位操作）

}

void led_display(uint8_t *ucled)
{
    uint8_t temp = 0x00;           // 临时变量，用于组装输出数据
    static uint8_t temp_old = 0xff; // 静态变量，保存上一次的输出数据（初始值0xff）
    
    // 1. 将ucled数组的8个元素组装为一个8位数据temp
    for(uint8_t i=0; i<8; i++){
        temp |= (ucled[i] << i);  // ucled[i]（0或1）写入temp的第i位
    }
    
    // 2. 仅当当前数据与上一次不同时，才更新输出（减少无效操作）
    if(temp != temp_old){
        // ① 清除GPIOC高8位（PC8~PC15）的原有数据
        GPIOC->ODR &= 0x00ff;  
        // ② 将新数据temp写入GPIOC高8位（PC8~PC15）
        GPIOC->ODR |= temp << 8;  
        // ③ 产生锁存脉冲，将PC8~PC15的数据锁存到LED
        GPIOD->BSRR |= 0x01<<2;  // PD2置高
        GPIOD->BRR |= 0x01<<2;   // PD2置低
        // ④ 更新历史数据，记录当前输出
        temp_old = temp;
    }
}

void led_task(void)
{

    ucled[0] = 0;
    led_display(ucled);
}