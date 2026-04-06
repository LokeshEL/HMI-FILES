#include <stdio.h>      /*标准输入输出定义*/
#include <stdlib.h>     /*标准函数库定义*/
#include <unistd.h>     /*Unix 标准函数定义*/
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>      /*文件控制定义*/
#include <sys/ipc.h>
#include <sys/sem.h>
#include <sys/ioctl.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <pthread.h>

#define SERVER_PORT 3000
#define SERVER_IP "192.168.100.112"//**************确定视觉系统的ip地址*********************************

#define TCP  1
#define UDP  0
#define TRUE 1
int Connect;
int Send;
int handle;
int Sent;
int receive_num;
char RcvBuf[4096];
void ThreadSendProc();
void ThreadRcvProc();
short Cnt;

void ProcessComx(int fd)
{
	while(TRUE)
	{
		Connect = GetLB(0);
		if(Connect)
		{
			handle = SetupConnect(TCP,SERVER_IP, SERVER_PORT); //连接至服务器
			if(handle > 0)
			{
				Pthread_cr(ThreadSendProc);//开启发送线程
				Pthread_cr(ThreadRcvProc); //开启接收线程
				SetLBON(1);
			}
			else 
			{
				SetLBOFF(1);
			} 
			SetLBOFF(0);
		}	
		Delay(100);
	}
}
void ThreadSendProc()
{
	while(TRUE)
	{		
		
		char SndBuf[1];
//*******************************************************一号摄像头发送数据区***********************************************************
				
		if(GetLB(1000))//********************一号摄像头发出拍摄信号
		{
			SetLBOFF(1100);
			SetLBOFF(1104);
			RcvBuf[0]=0;
		      SndBuf[0]=0x61;//*********************发送a
			//句柄,目标地址，字数
			WriteData(handle, SndBuf, 1);	
			SetLBOFF(1000);
		}
		Delay(1);

//******************************************************二号摄像头发送数据区***********************************************************

				
		if(GetLB(1001))//********************二号摄像头发出拍摄信号
		{
		SetLBOFF(1101);
		SetLBOFF(1105);
		RcvBuf[0]=0;
		      SndBuf[0]=0x62;//*********************发送b
			//句柄,目标地址，字数
			WriteData(handle, SndBuf, 1);	
			SetLBOFF(1001);
		}
		Delay(1);

//******************************************************三号摄像头发送数据区***********************************************************

				
		if(GetLB(1002))//********************三号摄像头发出拍摄信号
		{
		SetLBOFF(1102);
		SetLBOFF(1106);
		RcvBuf[0]=0;
		      SndBuf[0]=0x63;//*********************发送c
			//句柄,目标地址，字数
			WriteData(handle, SndBuf, 1);	
			SetLBOFF(1002);
		}
		Delay(1);

//******************************************************四号摄像头发送数据区***********************************************************

				
		if(GetLB(1003))//********************四号摄像头发出拍摄信号
		{
		SetLBOFF(1103);
		SetLBOFF(1107);
		RcvBuf[0]=0;
		      SndBuf[0]=0x64;//*********************发送d
			//句柄,目标地址，字数
			WriteData(handle, SndBuf, 1);	
			SetLBOFF(1003);
		}
		Delay(1);
		
	}
}

void ThreadRcvProc()
{
    int i;
	while (TRUE) 
	{
		receive_num=ReadData(handle, RcvBuf, 1024,200);
   		if(receive_num < 0)
    	{
       		SetLBON(3);
       		break;
		}
		else 
		{
			SetLBOFF(3);
//************************************邋NG信号给出******************************************************************8
			if (RcvBuf[0]==0x31)         //**********************1#NG     1
				{
					SetLBON(1100);
				}
			if (RcvBuf[0]==0x32)         //************************2#NG    2
				{
					SetLBON(1101);
				}
			if (RcvBuf[0]==0x33)		//**************************3#NG    3
				{
					SetLBON(1102);
				}
			if (RcvBuf[0]==0x34)		//*************************4#NG    4
				{
					SetLBON(1103);
				}

//************************************邋OK信号给出******************************************************************8
			if (RcvBuf[0]==0x65) 		//******************1#OK       e
				{
					SetLBON(1104);
				}
			if (RcvBuf[0]==0x66) 		//*********************2#OK    f
				{
					SetLBON(1105);
				}
			if (RcvBuf[0]==0x6a) 		//**********************3#OK    j
				{
					SetLBON(1106);
				}
			if (RcvBuf[0]==0x67) 		//************************4#OK    g
				{
					SetLBON(1107);
				}
		}
    	Delay(1);
	}
}

