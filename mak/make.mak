#$(info Entered global make.mak)
#$(info GLOBAL_LIB: $(GLOBAL_LIB))

$(GLOBAL_LIB):
	echo Creating $^
	@cd $(BASE)/sub/Global/ && make all DEBUG=$(DEBUG)
