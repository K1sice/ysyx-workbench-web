# npc/Makefile - 顶层调度Makefile
# 功能：实现模块化构建系统的路由功能

# 默认目标：显示使用说明
all:
	@echo "Usage: make MODULE=<module_name> [target]"
	@echo "Targets: compile, run, wave, clean"
	@echo "Example: make MODULE=Double_control_switch compile"

# 如果指定了MODULE参数，包含对应模块的Makefile
# 这使得每个模块可以有自己的构建规则
ifneq ($(MODULE),)
include $(MODULE)/Makefile
endif

# 通用目标转发规则：
# 将任意目标请求转发到对应模块的Makefile
# 例如 make MODULE=foo compile 会转换为 make -C foo compile
%::
	@if [ -z "$(MODULE)" ]; then \
        	echo "Error: MODULE not specified!"; \
        	exit 1; \
    	fi
	@$(MAKE) -C $(MODULE) $@

# 声明伪目标，避免与同名文件冲突
.PHONY: all
