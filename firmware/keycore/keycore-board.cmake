include("${KEYCORE_ROOT}/platform/rp2040/CMakeLists.txt")
function(keycore_board_attach target)
	target_sources(${target} PRIVATE "${CMAKE_CURRENT_FUNCTION_LIST_DIR}/master.cpp")
	target_link_libraries(${target} PRIVATE pico_stdlib pico_rand keycore::matrix keycore::split keycore::keyboard_hid keycore::mod_tap keycore::layer_tap keycore::configuration)
	keycore_add_rp2040_split(${target})
	# RP2040-Zero既定UARTのGP0/1はキー列に割り当て済み。
	pico_enable_stdio_uart(${target} 0)
	pico_enable_stdio_usb(${target} 0)
endfunction()
