################################################################################
# Automatically-generated file. Do not edit!
################################################################################

SHELL = cmd.exe

# Each subdirectory must supply rules for building sources it contributes
build-169301727: ../c2000.syscfg
	@echo 'SysConfig - building file: "$<"'
	"C:/ti/ccs2110/ccs/utils/sysconfig_1.29.1/sysconfig_cli.bat" -s "C:/ti/C2000Ware_26_01_00_00/.metadata/sdk.json" -d "F280013x" -p "48PT" -r "F280013x_48PT" --script "C:/Users/Administrator/workspace_ccstheia/empty_sysconfig_48pt/c2000.syscfg" -o "syscfg" --compiler ccs
	@echo 'Finished building: "$<"'
	@echo ' '

syscfg/board.c: build-169301727 ../c2000.syscfg
syscfg/board.h: build-169301727
syscfg/board.cmd.genlibs: build-169301727
syscfg/board.opt: build-169301727
syscfg/board.json: build-169301727
syscfg/pinmux.csv: build-169301727
syscfg/c2000ware_libraries.cmd.genlibs: build-169301727
syscfg/c2000ware_libraries.opt: build-169301727
syscfg/c2000ware_libraries.c: build-169301727
syscfg/c2000ware_libraries.h: build-169301727
syscfg/clocktree.h: build-169301727
syscfg: build-169301727

syscfg/%.obj: ./syscfg/%.c $(GEN_OPTS) | $(GEN_FILES) $(GEN_MISC_FILES)
	@echo 'C2000 Compiler - building file: "$<"'
	"C:/ti/ccs2110/ccs/tools/compiler/ti-cgt-c2000_25.11.1.LTS/bin/cl2000" -v28 -ml -mt --cla_support=cla2 --float_support=fpu32 --tmu_support=tmu0 -Ooff --include_path="C:/Users/Administrator/workspace_ccstheia/empty_sysconfig_48pt" --include_path="C:/ti/C2000Ware_26_01_00_00" --include_path="C:/Users/Administrator/workspace_ccstheia/empty_sysconfig_48pt/device" --include_path="C:/ti/C2000Ware_26_01_00_00/driverlib/f280013x/driverlib/" --include_path="C:/ti/ccs2110/ccs/tools/compiler/ti-cgt-c2000_25.11.1.LTS/include" --define=DEBUG --define=RAM --diag_suppress=10063 --diag_warning=225 --diag_wrap=off --display_error_number --gen_func_subsections=on --abi=eabi --preproc_with_compile --preproc_dependency="syscfg/$(basename $(<F)).d_raw" --include_path="C:/Users/Administrator/workspace_ccstheia/empty_sysconfig_48pt/CPU1_RAM/syscfg" --obj_directory="syscfg" $(GEN_OPTS__FLAG) "$<"
	@echo 'Finished building: "$<"'
	@echo ' '

%.obj: ../%.c $(GEN_OPTS) | $(GEN_FILES) $(GEN_MISC_FILES)
	@echo 'C2000 Compiler - building file: "$<"'
	"C:/ti/ccs2110/ccs/tools/compiler/ti-cgt-c2000_25.11.1.LTS/bin/cl2000" -v28 -ml -mt --cla_support=cla2 --float_support=fpu32 --tmu_support=tmu0 -Ooff --include_path="C:/Users/Administrator/workspace_ccstheia/empty_sysconfig_48pt" --include_path="C:/ti/C2000Ware_26_01_00_00" --include_path="C:/Users/Administrator/workspace_ccstheia/empty_sysconfig_48pt/device" --include_path="C:/ti/C2000Ware_26_01_00_00/driverlib/f280013x/driverlib/" --include_path="C:/ti/ccs2110/ccs/tools/compiler/ti-cgt-c2000_25.11.1.LTS/include" --define=DEBUG --define=RAM --diag_suppress=10063 --diag_warning=225 --diag_wrap=off --display_error_number --gen_func_subsections=on --abi=eabi --preproc_with_compile --preproc_dependency="$(basename $(<F)).d_raw" --include_path="C:/Users/Administrator/workspace_ccstheia/empty_sysconfig_48pt/CPU1_RAM/syscfg" $(GEN_OPTS__FLAG) "$<"
	@echo 'Finished building: "$<"'
	@echo ' '


