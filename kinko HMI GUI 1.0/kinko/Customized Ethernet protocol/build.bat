@echo off
set path=%path%;..\..\arm\bin

arm-none-linux-gnueabi-gcc.exe -fPIC -c plc_driver.c -o plc_driver.o 
arm-none-linux-gnueabi-gcc.exe -fPIC -c COMx.c -o COMx.o
arm-none-linux-gnueabi-gcc.exe -shared -fPIC -Wl,-soname,Customized_UART_protocol.so -o Customized_UART_protocol.so COMx.o plc_driver.o  -lc -lm 

REN "Customized_UART_protocol.so" "Customized Ethernet protocol.so"
COPY  /y  "Customized Ethernet protocol.so"  "..\..\lib\plc"
COPY  /y  "Customized Ethernet protocol.dll"  "..\..\lib\plc"
COPY  /y  "Customized Ethernet protocol.ge"  "..\..\lib\plc"

DEL *.o
DEL *.so
pause

