#include<stdio.h>
#include<stdlib.h>
#include<assert.h>
#include<nvboard.h>//NVBoard可视化库

#include"Vtop.h"  // 从top.v生成的硬件模型头文件
#include"verilated.h"//verilator核心库
#include"verilated_vcd_c.h"//VCD波形记录库

void nvboard_bind_all_pins(Vtop* top);

int main(int argc, char** argv) {  
    VerilatedContext* contextp = new VerilatedContext;//创建verilator上下文，用于管理仿真环境
    contextp->traceEverOn(true); // 开启波形记录 
    contextp->commandArgs(argc, argv);//解析命令行参数

    Vtop* top = new Vtop{contextp};//实例化硬件模型

    nvboard_bind_all_pins(top);  // 模型的引脚与NVboard虚拟外设绑定（LED、按键等）
    nvboard_init(); //初始化nvboard环境
    VerilatedVcdC* m_trace = new VerilatedVcdC; // 创建波形记录对象
    top->trace(m_trace, 99);  // 绑定硬件模型到波形记录器，99表示记录最详细的信号信息
    m_trace->open("wave.vcd");  // 波形文件
		        
    top->clk = 0;  // clk初始化时钟信号为低电平
    int n = 10;
    top->rst = 1;//置位复位信号
    while (n-- > 0){
	top->clk = !top->clk;//反转时钟（模拟时钟脉冲）
	top->eval();} //更新硬件模型状态
	top->rst = 0;//释放复位信号
	
	while (!contextp->gotFinish()) { //循环直到仿真结束
		nvboard_update(); //更新nvboard显示
	        contextp->timeInc(1);  // 推进仿真时间
		top->clk = !top->clk; //翻转时钟
		top->eval(); // eval()模型更新 可以理解为执行一次.v文件
		m_trace->dump(contextp->time()); // 记录波形
	}
	m_trace->close();//关闭波形文件
	delete top;//释放硬件模型
	delete contextp;//释放仿真上下文
	return 0;
}

