# versões utilizadas na criação do projeto (modifique a versão caso a sua seja diferente)
ALLEGRO_VERSION=5.0.10
MINGW_VERSION=4.7.0
# inserir diretório em que o allegro foi instalado 
FOLDER=

FOLDER_NAME=\allegro-$(ALLEGRO_VERSION)-mingw-$(MINGW_VERSION)
PATH_ALLEGRO=$(FOLDER)$(FOLDER_NAME)
LIB_ALLEGRO=\lib\liballegro-$(ALLEGRO_VERSION)-monolith-mt.a
INCLUDE_ALLEGRO=\include

SRC=..\src\invaders.c

all: invaders.exe

invaders.exe: invaders.o
	gcc -o invaders.exe invaders.o $(PATH_ALLEGRO)$(LIB_ALLEGRO)

invaders.o: $(SRC)
	gcc -I $(PATH_ALLEGRO)$(INCLUDE_ALLEGRO) -c $(SRC)
	
run:
	cd invaders.exe

clean:
	del invaders.o 
	del invaders.exe