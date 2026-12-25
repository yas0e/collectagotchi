# Collectagotchi - firmware for the ESP32-C3 SuperMini badge.
#
#
#   make            build the firmware
#   make flash      build, then flash bootloader + partition table + firmware
#   make art ART=f  write an art pack image to the 'art' partition
#   make box        factory reset
#   make monitor    serial log
#   make clean      remove object files
#   make fclean     remove everything the build generated
#   make re         fclean, then build

NAME		= collectagotchi

PIO			?= pio
PORT		?=
ART			?=

FIRMWARE	= .pio/build/$(NAME)/firmware.bin
ESPTOOL		= $(PIO) pkg exec -p tool-esptoolpy -- esptool.py --chip esp32c3 \
			  $(if $(PORT),--port $(PORT))

# Offsets and sizes from partitions.csv.
NVS_AT		= 0x9000
NVS_SIZE	= 0x5000
ART_AT		= 0x110000

all: $(NAME)

$(NAME):
	$(PIO) run

flash:
	$(PIO) run -t upload $(if $(PORT),--upload-port $(PORT))

art:
	@test -n "$(ART)" || { echo "usage: make art ART=path/to/art.bin"; exit 1; }
	$(ESPTOOL) write_flash $(ART_AT) $(ART)

box:
	$(ESPTOOL) erase_region $(NVS_AT) $(NVS_SIZE)

monitor:
	$(PIO) device monitor $(if $(PORT),--port $(PORT))

clean:
	$(PIO) run -t clean

fclean:
	rm -rf .pio build sdkconfig.$(NAME) sdkconfig.old

re: fclean all

.PHONY: all $(NAME) flash art box monitor clean fclean re
