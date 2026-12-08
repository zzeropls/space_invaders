ALLEGRO_VERSION=5.0.10 # versão do allegro utilizada no programa original
SRC=../src/invaders.c
LIBS=allegro-5 allegro_font-5 allegro_ttf-5 allegro_primitives-5 allegro_image-5 allegro_audio-5 allegro_acodec-5

all: allegro-install run

allegro-install:
	sudo apt update && sudo apt install build-essential pkg-config liballegro5-dev

invaders: $(SRC)
	gcc $(SRC) -o invaders $(shell pkg-config $(LIBS) --cflags --libs)

run: invaders
	./invaders
	
clean:
	rm -f invaders