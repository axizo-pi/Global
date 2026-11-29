#
# Subproject Global
#
# For the time being, use DEBUG version
#
#$(info Entered global.mak)

GLOBAL_DIR=$(BASE)/sub/Global/obj/debug

GLOBAL_LIB=$(GLOBAL_DIR)/libGlobal.a

LIB_DEPEND += ${GLOBAL_LIB}

INCLUDE_EXTERN+=\
 -I $(BASE)/sub/Global/src \

#$(info INCLUDE_EXTERN: $(INCLUDE_EXTERN))

LIB_EXTERN+= -L $(GLOBAL_DIR) -l Global
#$(info $(LIB_EXTERN))
