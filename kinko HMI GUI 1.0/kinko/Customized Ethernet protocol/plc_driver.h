/********************************************************************
  Copyright (C), 2005, eView HMItek (Shanghai) Ltd.
  All rights reserved.
  
  FileName: plc_driver.h
  Description:    PLC driver interface
  				通讯接口头文件描述了标准的接口定义和基本常量的宏定义
  				添加新协议只需要包含次文件，请勿任意修改
  				按协议不同，编写不同的plc_driver.c文件，而不修改本文件
       
  Revision history:         
      <author>  <time>   <version >   <desc>
      maxt    2005/3/30  0.1         build this program
      maxt    2005/4/18  0.3         增加ev_plc_init()

********************************************************************/

#define VERSION_A 0
#define VERSION_B 0
#define VERSION_C 1

enum _PLC_DRV_RETURN_CODE {plc_drv_success,plc_drv_send_error,plc_drv_timeout,plc_drv_select_error,plc_drv_range_out,plc_drv_checksum_error,plc_drv_buff_full};
typedef enum _PLC_DRV_RETURN_CODE PLC_DRV_RETURN_CODE;


/*全局结构体 ****************************************/
//串口初始化信息结构体
typedef struct {
        char *com_device; //传入的初始化串口字串指针
        int baud; // plain baud rate
        unsigned char parity;     // 0 for none, 1 for odd, 2 for even   
        unsigned char data_bits;
        unsigned char stop_bits;
        unsigned char mode; //工作方式（485 2W, 4W, 232）
  } PLC_SERIAL_INIT_PARAMETERS;

/*2 PLC_DRV_INIT_SETTINGS
串口初始化参数结构体
包括以下初始化信息：*/
typedef  struct {
int serial_handle;  //端口文件指针
unsigned short  mode; //工作方式（485 2W, 4W, 232）
unsigned short  driver_id; //PLC类型选择，用于在一个源文件集成多个PLC驱动的情况
unsigned int response_timeout;  //全局超时时间，无应答超时
unsigned int timeout1;//等待应答的时间，如西门子的E5响应时间，MODBUS1.5帧分隔时间
unsigned int timeout2; //应答时间2，保留备用
} PLC_DRV_INIT_SETTINGS;


/* 2 PLC_DRV_REG_ADDR
地址描述包括以下信息
PLC局号，寄存器类型，地址，子地址*/
typedef struct
{
unsigned short device_id;  //设备局号
unsigned char reg_type;   //寄存器地址数据宽度类型：0－bit , 1-byte, 2-word, 4-dword
unsigned char reg_id;   //PLC中某种数据宽度类型的不同地址类型,例如3X,4X，用户定义
unsigned int reg_addr;   //地址
unsigned short sub_addr;  //子地址
unsigned short reserved;   //保留
}PLC_DRV_REG_ADDR;

// 3 PLC_DRV_BUFF
//缓冲区信息如下：*/
typedef struct 
{
unsigned int length; 
unsigned char * buff;
}PLC_DRV_BUFF;

// 4 PLC_DRV_INFO
//驱动程序返回信息如下
typedef struct
{
unsigned short driver_no;  //驱动程序号
unsigned short version;
}PLC_DRV_INFO;

unsigned int ev_plc_init( PLC_SERIAL_INIT_PARAMETERS * serial_settings,PLC_DRV_INIT_SETTINGS * settings);
unsigned int ev_plc_read ( PLC_DRV_REG_ADDR * reg_addr , PLC_DRV_BUFF * buff ,  PLC_DRV_INIT_SETTINGS * settings);
unsigned int ev_plc_write ( PLC_DRV_REG_ADDR * reg_addr , PLC_DRV_BUFF * buff, PLC_DRV_INIT_SETTINGS * settings );
unsigned int ev_plc_driver_info (PLC_DRV_INFO * info);
unsigned int ev_plc_slave_main (short plc_slave_id, int * local_bit, short * local_word, int semid, PLC_DRV_INIT_SETTINGS * settings);

