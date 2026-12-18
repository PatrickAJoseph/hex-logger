################################################################################
# Automatically-generated file. Do not edit!
################################################################################

SHELL = cmd.exe

# Each subdirectory must supply rules for building sources it contributes
%.o: ../%.c $(GEN_OPTS) | $(GEN_FILES) $(GEN_MISC_FILES)
	@echo 'Arm Compiler - building file: "$<"'
	"C:/ti/ccs2100/ccs/tools/compiler/ti-cgt-armllvm_5.1.1.LTS/bin/tiarmclang.exe" -c -march=thumbv6m -mcpu=cortex-m0plus -mfloat-abi=soft -mlittle-endian -mthumb -Oz -I"F:/Projects/hex-logger/hex-logger/hex-logger-firmware/empty_LP_EM_CC2340R5_freertos_ticlang" -I"F:/Projects/hex-logger/hex-logger/hex-logger-firmware/empty_LP_EM_CC2340R5_freertos_ticlang/Debug" -I"C:/ti/simplelink_lowpower_f3_sdk_9_14_00_39/source" -I"C:/ti/simplelink_lowpower_f3_sdk_9_14_00_39/kernel/freertos" -I"C:/ti/simplelink_lowpower_f3_sdk_9_14_00_39/source/ti/posix/ticlang" -I"C:/ti/simplelink_lowpower_f3_sdk_9_14_00_39/source/third_party/freertos/include" -I"C:/ti/simplelink_lowpower_f3_sdk_9_14_00_39/source/third_party/freertos/portable/GCC/ARM_CM0" -gdwarf-3 -MMD -MP -MF"$(basename $(<F)).d_raw" -MT"$(@)" -I"F:/Projects/hex-logger/hex-logger/hex-logger-firmware/empty_LP_EM_CC2340R5_freertos_ticlang/Debug/syscfg"  $(GEN_OPTS__FLAG) -o"$@" "$<"
	@echo 'Finished building: "$<"'
	@echo ' '

build-1151287007: ../empty.syscfg
	@echo 'SysConfig - building file: "$<"'
	"C:/ti/sysconfig_1.23.2/sysconfig_cli.bat" -s "C:/ti/simplelink_lowpower_f3_sdk_9_14_00_39/.metadata/product.json" --script "F:/Projects/hex-logger/hex-logger/hex-logger-firmware/empty_LP_EM_CC2340R5_freertos_ticlang/empty.syscfg" -o "syscfg" --compiler ticlang
	@echo 'Finished building: "$<"'
	@echo ' '

syscfg/ti_devices_config.c: build-1151287007 ../empty.syscfg
syscfg/ti_drivers_config.c: build-1151287007
syscfg/ti_drivers_config.h: build-1151287007
syscfg/ti_utils_build_linker.cmd.genlibs: build-1151287007
syscfg/ti_utils_build_linker.cmd.genmap: build-1151287007
syscfg/ti_utils_build_compiler.opt: build-1151287007
syscfg/syscfg_c.rov.xs: build-1151287007
syscfg/FreeRTOSConfig.h: build-1151287007
syscfg/ti_freertos_config.c: build-1151287007
syscfg/ti_freertos_portable_config.c: build-1151287007
syscfg: build-1151287007

syscfg/%.o: ./syscfg/%.c $(GEN_OPTS) | $(GEN_FILES) $(GEN_MISC_FILES)
	@echo 'Arm Compiler - building file: "$<"'
	"C:/ti/ccs2100/ccs/tools/compiler/ti-cgt-armllvm_5.1.1.LTS/bin/tiarmclang.exe" -c -march=thumbv6m -mcpu=cortex-m0plus -mfloat-abi=soft -mlittle-endian -mthumb -Oz -I"F:/Projects/hex-logger/hex-logger/hex-logger-firmware/empty_LP_EM_CC2340R5_freertos_ticlang" -I"F:/Projects/hex-logger/hex-logger/hex-logger-firmware/empty_LP_EM_CC2340R5_freertos_ticlang/Debug" -I"C:/ti/simplelink_lowpower_f3_sdk_9_14_00_39/source" -I"C:/ti/simplelink_lowpower_f3_sdk_9_14_00_39/kernel/freertos" -I"C:/ti/simplelink_lowpower_f3_sdk_9_14_00_39/source/ti/posix/ticlang" -I"C:/ti/simplelink_lowpower_f3_sdk_9_14_00_39/source/third_party/freertos/include" -I"C:/ti/simplelink_lowpower_f3_sdk_9_14_00_39/source/third_party/freertos/portable/GCC/ARM_CM0" -gdwarf-3 -MMD -MP -MF"syscfg/$(basename $(<F)).d_raw" -MT"$(@)" -I"F:/Projects/hex-logger/hex-logger/hex-logger-firmware/empty_LP_EM_CC2340R5_freertos_ticlang/Debug/syscfg"  $(GEN_OPTS__FLAG) -o"$@" "$<"
	@echo 'Finished building: "$<"'
	@echo ' '


