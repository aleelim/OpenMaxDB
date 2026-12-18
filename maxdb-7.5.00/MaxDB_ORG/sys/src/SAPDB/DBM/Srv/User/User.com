#
# include dependencies (do not edit)
#
DBMSrvUsr_Password.cpp inc=:ToolsCommon/Tools_HexBuffer.hpp,\
    :SAPDB/SAPDBCommon/SAPDB_string.h,hsp02.h,\
    :SAPDB/DBM/Srv/User/DBMSrvUsr_Password.hpp
DBMSrvUsr_Password.hpp inc=gsp00

