################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../own/USB.c \
../own/motor.c \
../own/sensor.c \
../own/task.c 

OBJS += \
./own/USB.o \
./own/motor.o \
./own/sensor.o \
./own/task.o 

C_DEPS += \
./own/USB.d \
./own/motor.d \
./own/sensor.d \
./own/task.d 


# Each subdirectory must supply rules for building sources it contributes
own/%.o own/%.su own/%.cyclo: ../own/%.c own/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m7 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F746xx -c -I../Core/Inc -I../Drivers/STM32F7xx_HAL_Driver/Inc -I../Drivers/STM32F7xx_HAL_Driver/Inc/Legacy -I../Drivers/CMSIS/Device/ST/STM32F7xx/Include -I../Drivers/CMSIS/Include -I../USB_DEVICE/App -I../USB_DEVICE/Target -I../Middlewares/ST/STM32_USB_Device_Library/Core/Inc -I../Middlewares/ST/STM32_USB_Device_Library/Class/CDC/Inc -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-sp-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-own

clean-own:
	-$(RM) ./own/USB.cyclo ./own/USB.d ./own/USB.o ./own/USB.su ./own/motor.cyclo ./own/motor.d ./own/motor.o ./own/motor.su ./own/sensor.cyclo ./own/sensor.d ./own/sensor.o ./own/sensor.su ./own/task.cyclo ./own/task.d ./own/task.o ./own/task.su

.PHONY: clean-own

