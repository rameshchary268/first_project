################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Application/BLE.c \
../Application/Crc.c \
../Application/Delay.c \
../Application/Flash.c \
../Application/WIFI.c 

OBJS += \
./Application/BLE.o \
./Application/Crc.o \
./Application/Delay.o \
./Application/Flash.o \
./Application/WIFI.o 

C_DEPS += \
./Application/BLE.d \
./Application/Crc.d \
./Application/Delay.d \
./Application/Flash.d \
./Application/WIFI.d 


# Each subdirectory must supply rules for building sources it contributes
Application/%.o Application/%.su Application/%.cyclo: ../Application/%.c Application/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m33 -std=gnu11 -g3 -DDEBUG -DTX_INCLUDE_USER_DEFINE_FILE -DTX_SINGLE_MODE_NON_SECURE=1 -DUX_INCLUDE_USER_DEFINE_FILE -DUSE_HAL_DRIVER -DSTM32U585xx -DSTM32_THREAD_SAFE_STRATEGY=2 -c -I../Core/Inc -I../AZURE_RTOS/App -I../USBX/App -I../USBX/Target -I../Drivers/STM32U5xx_HAL_Driver/Inc -I../Drivers/STM32U5xx_HAL_Driver/Inc/Legacy -I../Middlewares/ST/threadx/common/inc -I../Drivers/CMSIS/Device/ST/STM32U5xx/Include -I../Middlewares/ST/threadx/ports/cortex_m33/gnu/inc -I../Middlewares/ST/usbx/common/core/inc -I../Middlewares/ST/usbx/ports/generic/inc -I../Middlewares/ST/usbx/common/usbx_stm32_device_controllers -I../Middlewares/ST/usbx/common/usbx_device_classes/inc -I../Drivers/CMSIS/Include -I../Core/ThreadSafe -I../Middlewares/ST/threadx/utility/low_power -I"C:/Users/RameshcharyVadla/OneDrive - ILENSYS TECHNOLOGIES PVT. LTD/STM32ubeIDE_Coiambatore/Package tracker/DATA_LOGGER/Application" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-Application

clean-Application:
	-$(RM) ./Application/BLE.cyclo ./Application/BLE.d ./Application/BLE.o ./Application/BLE.su ./Application/Crc.cyclo ./Application/Crc.d ./Application/Crc.o ./Application/Crc.su ./Application/Delay.cyclo ./Application/Delay.d ./Application/Delay.o ./Application/Delay.su ./Application/Flash.cyclo ./Application/Flash.d ./Application/Flash.o ./Application/Flash.su ./Application/WIFI.cyclo ./Application/WIFI.d ./Application/WIFI.o ./Application/WIFI.su

.PHONY: clean-Application

