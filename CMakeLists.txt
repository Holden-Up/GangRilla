#https://github.com/meemknight/raylibCmakeSetup
#Version 1.0.0

cmake_minimum_required(VERSION 3.16...4.3)

set(CMAKE_CXX_STANDARD 17)

#! ! ! ! ! ! !
#set this to ON instead of OFF to ship the game!
#basically this will change the RESOURCES_PATH to be the local path
#! ! ! ! ! ! !
set(PRODUCTION_BUILD OFF CACHE BOOL "Make this a production build" FORCE)
#delete the out folder after changing if visual studio doesn recognize the change!

#package.bat passes -DSHIP_GAME=ON to make a shippable build without editing this file
if(SHIP_GAME)
set(PRODUCTION_BUILD ON)
endif()

if(MSVC) 
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Release>:Release>")
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
add_compile_options(/arch:AVX2) #make sure SIMD optimizations take place
endif()

set(CMAKE_INTERPROCEDURAL_OPTIMIZATION TRUE) #link time optimization

# Ensure SFML is built as static libraries
set(BUILD_SHARED_LIBS OFF CACHE BOOL "Build Raylib as static libraries" FORCE)




project(mygame)

#the browser (WebAssembly) build, made with build_web.bat
if(EMSCRIPTEN)
	set(PLATFORM "Web" CACHE STRING "Platform to build for." FORCE)
	set(CMAKE_INTERPROCEDURAL_OPTIMIZATION FALSE)
endif()




#Add raylib, and here you would add other libraries if needed!
add_subdirectory(thirdparty/raylib-5.0)
if(NOT EMSCRIPTEN) #the game doesn't use these, so the web build leaves them out
	add_subdirectory(thirdparty/imgui-docking)
	add_subdirectory(thirdparty/rlImGui)
endif()


# MY_SOURCES is defined to be a list of all the source files for my game 
# DON'T ADD THE SOURCES BY HAND, they are already added with this macro
file(GLOB_RECURSE MY_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp")


add_executable("${CMAKE_PROJECT_NAME}")

set_property(TARGET "${CMAKE_PROJECT_NAME}" PROPERTY CXX_STANDARD 17)



if(EMSCRIPTEN)
	#resources are packaged with the page and appear at /resources
	target_compile_definitions("${CMAKE_PROJECT_NAME}" PUBLIC RESOURCES_PATH="/resources/" PRODUCTION_BUILD=0)

elseif(PRODUCTION_BUILD)
	# setup the ASSETS_PATH macro to be in the root folder of your exe
	target_compile_definitions("${CMAKE_PROJECT_NAME}" PUBLIC RESOURCES_PATH="./resources/") 

	# remove the option to debug asserts.
	target_compile_definitions("${CMAKE_PROJECT_NAME}" PUBLIC PRODUCTION_BUILD=1) 

else()
	# This is useful to get an ASSETS_PATH in your IDE during development
	target_compile_definitions("${CMAKE_PROJECT_NAME}" PUBLIC RESOURCES_PATH="${CMAKE_CURRENT_SOURCE_DIR}/resources/")
	target_compile_definitions("${CMAKE_PROJECT_NAME}" PUBLIC PRODUCTION_BUILD=0) 

endif()

target_sources("${CMAKE_PROJECT_NAME}" PRIVATE ${MY_SOURCES} )

#the exe/window icon and the name and version Windows shows for the game
if(WIN32)
	target_sources("${CMAKE_PROJECT_NAME}" PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/windows/gangrilla.rc")
endif()


if(MSVC) # If using the VS compiler...

	target_compile_definitions("${CMAKE_PROJECT_NAME}" PUBLIC _CRT_SECURE_NO_WARNINGS)


	#no console window in the shipped game
	if(PRODUCTION_BUILD)
		set_target_properties("${CMAKE_PROJECT_NAME}" PROPERTIES LINK_FLAGS "/SUBSYSTEM:WINDOWS /ENTRY:mainCRTStartup")
	endif()
	


endif()

target_include_directories("${CMAKE_PROJECT_NAME}" PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/include/")



# Link raylib library statically, Here wou would add other libraries!
if(EMSCRIPTEN)
	target_link_libraries("${CMAKE_PROJECT_NAME}" PRIVATE raylib)
	set_target_properties("${CMAKE_PROJECT_NAME}" PROPERTIES OUTPUT_NAME "index" SUFFIX ".html")
	target_link_options("${CMAKE_PROJECT_NAME}" PRIVATE
		-sUSE_GLFW=3 -sALLOW_MEMORY_GROWTH=1 -sFORCE_FILESYSTEM=1
		"SHELL:--shell-file ${CMAKE_CURRENT_SOURCE_DIR}/web/shell.html"
		"SHELL:--preload-file ${CMAKE_CURRENT_SOURCE_DIR}/resources@/resources"
		"SHELL:--preload-file ${CMAKE_CURRENT_SOURCE_DIR}/thirdparty/imgui-docking/imgui/misc/fonts/Roboto-Medium.ttf@/fonts/Roboto-Medium.ttf"
	)
else()
	target_link_libraries("${CMAKE_PROJECT_NAME}" PRIVATE
		raylib_static imgui rlimgui
	)
endif()
