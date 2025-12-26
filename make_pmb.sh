sed -e 's/[@]VMAJOR[@]/1/'    \
	-e 's/[@]VMINOR[@]/0/'     \
	-e 's/[@]VFIX[@]/0/'         \
	-e 's/[@]VSU[@]/1.1.0/'           \
	-e 's/[@]VSEP[@]/"-"/'       \
	-e 's/[@]CID[@]/0/'      include/version.h.in > include/version.h
sdcc --opt-code-size -Wl,-Os -mpic16 -p18f46j50 -DDEBUG -DBOARD_INC=pmb_boardv2 --use-non-free --Werror -DLOG_ENABLED=1 -DLOG_LEVEL_ENABLED=4 -D__PRJ_NAME__=fw-pmb --print-search-dirs | sed -e "/:/d"  -e "s/^/-I/" >> .clang_complete
sdcc --opt-code-size -Wl,-Os -mpic16 -p18f46j50 -DDEBUG -DBOARD_INC=pmb_boardv2 --use-non-free --Werror -DLOG_ENABLED=1 -DLOG_LEVEL_ENABLED=4 -D__PRJ_NAME__=fw-pmb --print-search-dirs | sed -e "/:/d"  -e "s/^/set path+=/" >> .vimlocal
mkdir build
mkdir build/obj
sdcc -MP -MD -o build/obj/crt0i.c.o /usr/local/share/sdcc/lib/src/pic16/startup/crt0i.c --opt-code-size -Wl,-Os -mpic16 -p18f46j50 -DDEBUG -DBOARD_INC=pmb_boardv2 --use-non-free --Werror -DLOG_ENABLED=1 -DLOG_LEVEL_ENABLED=4 -D__PRJ_NAME__=fw-pmb -Iinclude
sdcc -c -o build/obj/crt0i.c.o /usr/local/share/sdcc/lib/src/pic16/startup/crt0i.c --opt-code-size -Wl,-Os -mpic16 -p18f46j50 -DDEBUG -DBOARD_INC=pmb_boardv2 --use-non-free --Werror -DLOG_ENABLED=1 -DLOG_LEVEL_ENABLED=4 -D__PRJ_NAME__=fw-pmb -Iinclude
sdcc -MP -MD -o build/obj/calc.c.o src/calc.c --opt-code-size -Wl,-Os -mpic16 -p18f46j50 -DDEBUG -DBOARD_INC=pmb_boardv2 --use-non-free --Werror -DLOG_ENABLED=1 -DLOG_LEVEL_ENABLED=4 -D__PRJ_NAME__=fw-pmb -Iinclude
sdcc -c -o build/obj/calc.c.o src/calc.c --opt-code-size -Wl,-Os -mpic16 -p18f46j50 -DDEBUG -DBOARD_INC=pmb_boardv2 --use-non-free --Werror -DLOG_ENABLED=1 -DLOG_LEVEL_ENABLED=4 -D__PRJ_NAME__=fw-pmb -Iinclude
sdcc -MP -MD -o build/obj/cmd.c.o src/cmd.c --opt-code-size -Wl,-Os -mpic16 -p18f46j50 -DDEBUG -DBOARD_INC=pmb_boardv2 --use-non-free --Werror -DLOG_ENABLED=1 -DLOG_LEVEL_ENABLED=4 -D__PRJ_NAME__=fw-pmb -Iinclude
sdcc -c -o build/obj/cmd.c.o src/cmd.c --opt-code-size -Wl,-Os -mpic16 -p18f46j50 -DDEBUG -DBOARD_INC=pmb_boardv2 --use-non-free --Werror -DLOG_ENABLED=1 -DLOG_LEVEL_ENABLED=4 -D__PRJ_NAME__=fw-pmb -Iinclude
sdcc -MP -MD -o build/obj/error_handler.c.o src/error_handler.c --opt-code-size -Wl,-Os -mpic16 -p18f46j50 -DDEBUG -DBOARD_INC=pmb_boardv2 --use-non-free --Werror -DLOG_ENABLED=1 -DLOG_LEVEL_ENABLED=4 -D__PRJ_NAME__=fw-pmb -Iinclude
sdcc -c -o build/obj/error_handler.c.o src/error_handler.c --opt-code-size -Wl,-Os -mpic16 -p18f46j50 -DDEBUG -DBOARD_INC=pmb_boardv2 --use-non-free --Werror -DLOG_ENABLED=1 -DLOG_LEVEL_ENABLED=4 -D__PRJ_NAME__=fw-pmb -Iinclude
sdcc -MP -MD -o build/obj/flash.c.o src/flash.c --opt-code-size -Wl,-Os -mpic16 -p18f46j50 -DDEBUG -DBOARD_INC=pmb_boardv2 --use-non-free --Werror -DLOG_ENABLED=1 -DLOG_LEVEL_ENABLED=4 -D__PRJ_NAME__=fw-pmb -Iinclude
sdcc -c -o build/obj/flash.c.o src/flash.c --opt-code-size -Wl,-Os -mpic16 -p18f46j50 -DDEBUG -DBOARD_INC=pmb_boardv2 --use-non-free --Werror -DLOG_ENABLED=1 -DLOG_LEVEL_ENABLED=4 -D__PRJ_NAME__=fw-pmb -Iinclude
sdcc -MP -MD -o build/obj/gpio.c.o src/gpio.c --opt-code-size -Wl,-Os -mpic16 -p18f46j50 -DDEBUG -DBOARD_INC=pmb_boardv2 --use-non-free --Werror -DLOG_ENABLED=1 -DLOG_LEVEL_ENABLED=4 -D__PRJ_NAME__=fw-pmb -Iinclude
sdcc -c -o build/obj/gpio.c.o src/gpio.c --opt-code-size -Wl,-Os -mpic16 -p18f46j50 -DDEBUG -DBOARD_INC=pmb_boardv2 --use-non-free --Werror -DLOG_ENABLED=1 -DLOG_LEVEL_ENABLED=4 -D__PRJ_NAME__=fw-pmb -Iinclude
sdcc -MP -MD -o build/obj/interrupts.c.o src/interrupts.c --opt-code-size -Wl,-Os -mpic16 -p18f46j50 -DDEBUG -DBOARD_INC=pmb_boardv2 --use-non-free --Werror -DLOG_ENABLED=1 -DLOG_LEVEL_ENABLED=4 -D__PRJ_NAME__=fw-pmb -Iinclude
sdcc -c -o build/obj/interrupts.c.o src/interrupts.c --opt-code-size -Wl,-Os -mpic16 -p18f46j50 -DDEBUG -DBOARD_INC=pmb_boardv2 --use-non-free --Werror -DLOG_ENABLED=1 -DLOG_LEVEL_ENABLED=4 -D__PRJ_NAME__=fw-pmb -Iinclude
sdcc -MP -MD -o build/obj/main.c.o src/main.c --opt-code-size -Wl,-Os -mpic16 -p18f46j50 -DDEBUG -DBOARD_INC=pmb_boardv2 --use-non-free --Werror -DLOG_ENABLED=1 -DLOG_LEVEL_ENABLED=4 -D__PRJ_NAME__=fw-pmb -Iinclude
sdcc -c -o build/obj/main.c.o src/main.c --opt-code-size -Wl,-Os -mpic16 -p18f46j50 -DDEBUG -DBOARD_INC=pmb_boardv2 --use-non-free --Werror -DLOG_ENABLED=1 -DLOG_LEVEL_ENABLED=4 -D__PRJ_NAME__=fw-pmb -Iinclude
sdcc -MP -MD -o build/obj/mcp3204.c.o src/mcp3204.c --opt-code-size -Wl,-Os -mpic16 -p18f46j50 -DDEBUG -DBOARD_INC=pmb_boardv2 --use-non-free --Werror -DLOG_ENABLED=1 -DLOG_LEVEL_ENABLED=4 -D__PRJ_NAME__=fw-pmb -Iinclude
sdcc -c -o build/obj/mcp3204.c.o src/mcp3204.c --opt-code-size -Wl,-Os -mpic16 -p18f46j50 -DDEBUG -DBOARD_INC=pmb_boardv2 --use-non-free --Werror -DLOG_ENABLED=1 -DLOG_LEVEL_ENABLED=4 -D__PRJ_NAME__=fw-pmb -Iinclude
sdcc -MP -MD -o build/obj/sample.c.o src/sample.c --opt-code-size -Wl,-Os -mpic16 -p18f46j50 -DDEBUG -DBOARD_INC=pmb_boardv2 --use-non-free --Werror -DLOG_ENABLED=1 -DLOG_LEVEL_ENABLED=4 -D__PRJ_NAME__=fw-pmb -Iinclude
sdcc -c -o build/obj/sample.c.o src/sample.c --opt-code-size -Wl,-Os -mpic16 -p18f46j50 -DDEBUG -DBOARD_INC=pmb_boardv2 --use-non-free --Werror -DLOG_ENABLED=1 -DLOG_LEVEL_ENABLED=4 -D__PRJ_NAME__=fw-pmb -Iinclude
sdcc -MP -MD -o build/obj/spi.c.o src/spi.c --opt-code-size -Wl,-Os -mpic16 -p18f46j50 -DDEBUG -DBOARD_INC=pmb_boardv2 --use-non-free --Werror -DLOG_ENABLED=1 -DLOG_LEVEL_ENABLED=4 -D__PRJ_NAME__=fw-pmb -Iinclude
sdcc -c -o build/obj/spi.c.o src/spi.c --opt-code-size -Wl,-Os -mpic16 -p18f46j50 -DDEBUG -DBOARD_INC=pmb_boardv2 --use-non-free --Werror -DLOG_ENABLED=1 -DLOG_LEVEL_ENABLED=4 -D__PRJ_NAME__=fw-pmb -Iinclude
sdcc -MP -MD -o build/obj/storage.c.o src/storage.c --opt-code-size -Wl,-Os -mpic16 -p18f46j50 -DDEBUG -DBOARD_INC=pmb_boardv2 --use-non-free --Werror -DLOG_ENABLED=1 -DLOG_LEVEL_ENABLED=4 -D__PRJ_NAME__=fw-pmb -Iinclude
sdcc -c -o build/obj/storage.c.o src/storage.c --opt-code-size -Wl,-Os -mpic16 -p18f46j50 -DDEBUG -DBOARD_INC=pmb_boardv2 --use-non-free --Werror -DLOG_ENABLED=1 -DLOG_LEVEL_ENABLED=4 -D__PRJ_NAME__=fw-pmb -Iinclude
sdcc -MP -MD -o build/obj/switches.c.o src/switches.c --opt-code-size -Wl,-Os -mpic16 -p18f46j50 -DDEBUG -DBOARD_INC=pmb_boardv2 --use-non-free --Werror -DLOG_ENABLED=1 -DLOG_LEVEL_ENABLED=4 -D__PRJ_NAME__=fw-pmb -Iinclude
sdcc -c -o build/obj/switches.c.o src/switches.c --opt-code-size -Wl,-Os -mpic16 -p18f46j50 -DDEBUG -DBOARD_INC=pmb_boardv2 --use-non-free --Werror -DLOG_ENABLED=1 -DLOG_LEVEL_ENABLED=4 -D__PRJ_NAME__=fw-pmb -Iinclude
sdcc -MP -MD -o build/obj/timer.c.o src/timer.c --opt-code-size -Wl,-Os -mpic16 -p18f46j50 -DDEBUG -DBOARD_INC=pmb_boardv2 --use-non-free --Werror -DLOG_ENABLED=1 -DLOG_LEVEL_ENABLED=4 -D__PRJ_NAME__=fw-pmb -Iinclude
sdcc -c -o build/obj/timer.c.o src/timer.c --opt-code-size -Wl,-Os -mpic16 -p18f46j50 -DDEBUG -DBOARD_INC=pmb_boardv2 --use-non-free --Werror -DLOG_ENABLED=1 -DLOG_LEVEL_ENABLED=4 -D__PRJ_NAME__=fw-pmb -Iinclude
sdcc -MP -MD -o build/obj/uart_int.c.o src/uart_int.c --opt-code-size -Wl,-Os -mpic16 -p18f46j50 -DDEBUG -DBOARD_INC=pmb_boardv2 --use-non-free --Werror -DLOG_ENABLED=1 -DLOG_LEVEL_ENABLED=4 -D__PRJ_NAME__=fw-pmb -Iinclude
sdcc -c -o build/obj/uart_int.c.o src/uart_int.c --opt-code-size -Wl,-Os -mpic16 -p18f46j50 -DDEBUG -DBOARD_INC=pmb_boardv2 --use-non-free --Werror -DLOG_ENABLED=1 -DLOG_LEVEL_ENABLED=4 -D__PRJ_NAME__=fw-pmb -Iinclude
sdcc      build/obj/crt0i.c.o     build/obj/calc.c.o     build/obj/cmd.c.o     build/obj/error_handler.c.o     build/obj/flash.c.o     build/obj/gpio.c.o     build/obj/interrupts.c.o     build/obj/main.c.o     build/obj/mcp3204.c.o     build/obj/sample.c.o     build/obj/spi.c.o     build/obj/storage.c.o     build/obj/switches.c.o     build/obj/timer.c.o     build/obj/uart_int.c.o /usr/local/share/sdcc/lib/pic16/libc18f.lib /usr/local/share/sdcc/lib/pic16/libm18f.lib  --opt-code-size -mpic16 -p18f46j50 --use-non-free --Werror --no-crt -Wl,--no-cinit-warnings -Wl,-s,18f46j50_g.lkr -Wl,--map -o build/fw-pmb_18f46j50.hex
size build/fw-pmb_18f46j50.hex
echo "DONE"
