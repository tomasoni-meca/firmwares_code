#set(srcs
 #   "../firmware_A0/components/control_out.c"
  #  "../firmware_A0/global/global.c"
   # "../firmware_A0/init/init.c"
#)

idf_component_register(SRCS "firmwares_base.c" ${srcs}
    INCLUDE_DIRS "."
    REQUIRES
)
