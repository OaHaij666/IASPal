# UE4SS 30afe5ff embeds PUC Lua 5.4.7 without exporting its C API.
# Link the matching API privately. Never pass objects across Lua versions.
include(FetchContent)
if(POLICY CMP0135)
  cmake_policy(SET CMP0135 NEW)
endif()
FetchContent_Declare(ig_lua
  URL https://www.lua.org/ftp/lua-5.4.7.tar.gz
  URL_HASH SHA256=9fbf5e28ef86c69858f6d3d34eccc32e911c1a28b4120ff3e84aaa70cfbf1e30)
FetchContent_MakeAvailable(ig_lua)
set(lua_dir "${ig_lua_SOURCE_DIR}/src")
file(GLOB lua_sources "${lua_dir}/*.c")
list(REMOVE_ITEM lua_sources "${lua_dir}/lua.c" "${lua_dir}/luac.c")
add_library(ig_lua54 STATIC ${lua_sources})
set_target_properties(ig_lua54 PROPERTIES POSITION_INDEPENDENT_CODE ON C_VISIBILITY_PRESET hidden)
target_include_directories(ig_lua54 PUBLIC "${lua_dir}")
if(UNIX)
  target_compile_definitions(ig_lua54 PRIVATE LUA_USE_LINUX)
  target_link_libraries(ig_lua54 PUBLIC m ${CMAKE_DL_LIBS})
endif()
