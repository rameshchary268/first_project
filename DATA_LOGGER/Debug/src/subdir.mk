################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../src/BLE.c \
../src/Crc.c \
../src/Delay.c \
../src/Flash.c \
../src/WIFI.c 

OBJS += \
./src/BLE.o \
./src/Crc.o \
./src/Delay.o \
./src/Flash.o \
./src/WIFI.o 

C_DEPS += \
./src/BLE.d \
./src/Crc.d \
./src/Delay.d \
./src/Flash.d \
./src/WIFI.d 


# Each subdirectory must supply rules for building sources it contributes
src/%.o src/%.su src/%.cyclo: ../src/%.c src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m33 -std=gnu11 -g3 -DDEBUG -DTX_INCLUDE_USER_DEFINE_FILE -DTX_SINGLE_MODE_NON_SECURE=1 -DUX_INCLUDE_USER_DEFINE_FILE -DUSE_HAL_DRIVER -DSTM32U585xx -DSTM32_THREAD_SAFE_STRATEGY=2 -c -I../Core/Inc -I../AZURE_RTOS/App -I../USBX/App -I../USBX/Target -I../Drivers/STM32U5xx_HAL_Driver/Inc -I../Drivers/STM32U5xx_HAL_Driver/Inc/Legacy -I../Middlewares/ST/threadx/common/inc -I../Drivers/CMSIS/Device/ST/STM32U5xx/Include -I../Middlewares/ST/threadx/ports/cortex_m33/gnu/inc -I../Middlewares/ST/usbx/common/core/inc -I../Middlewares/ST/usbx/ports/generic/inc -I../Middlewares/ST/usbx/common/usbx_stm32_device_controllers -I../Middlewares/ST/usbx/common/usbx_device_classes/inc -I../Drivers/CMSIS/Include -I../Core/ThreadSafe -I../Middlewares/ST/threadx/utility/low_power -I"C:/Users/RameshcharyVadla/OneDrive - ILENSYS TECHNOLOGIES PVT. LTD/STM32ubeIDE_Coiambatore/Package tracker/DATA_LOGGER/Application" -I"C:/Users/RameshcharyVadla/OneDrive - ILENSYS TECHNOLOGIES PVT. LTD/STM32ubeIDE_Coiambatore/Package tracker/DATA_LOGGER/src" -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-src

clean-src:
	-$(RM) ./src/BLE.cyclo ./src/BLE.d ./src/BLE.o ./src/BLE.su ./src/Crc.cyclo ./src/Crc.d ./src/Crc.o ./src/Crc.su ./src/Delay.cyclo ./src/Delay.d ./src/Delay.o ./src/Delay.su ./src/Flash.cyclo ./src/Flash.d ./src/Flash.o ./src/Flash.su ./src/WIFI.cyclo ./src/WIFI.d ./src/WIFI.o ./src/WIFI.su

.PHONY: clean-src

