WEB_INC := deps/web/include
WEB_LIB := deps/web/lib
WEB_SHELL := external/raylib/src/shell.html
CMAKE := $(shell command -v cmake)
WEB_SOUND_FLAGS := -sFORCE_FILESYSTEM=1 \
  --preload-file sounds/fail.wav@sounds/fail.wav \
  --preload-file sounds/powerup.wav@sounds/powerup.wav \
  --preload-file sounds/laser_hit.wav@sounds/laser_hit.wav \
  --preload-file sounds/impact.wav@sounds/impact.wav

.PHONY: default web web-lib serve-web clean-web

default:
	gcc main.c -o main \
		-Iinclude -Llib \
		-lraylib -lGL -lm -lpthread -ldl -lrt -lX11

web: web-lib
	mkdir -p web
	emcc -std=gnu99 -DPLATFORM_WEB \
		-include $(WEB_INC)/raylib.h \
		-I$(WEB_INC) \
		main.c -o web/index.html \
		-L$(WEB_LIB) -lraylib \
		-s USE_GLFW=3 \
		-s ASYNCIFY \
		-s ALLOW_MEMORY_GROWTH=1 \
		-s EXPORTED_RUNTIME_METHODS=ccall \
		-s MINIFY_HTML=0 \
		$(WEB_SOUND_FLAGS) \
		--shell-file $(WEB_SHELL)

web-lib:
	emcmake cmake -S external/raylib -B build/raylib-web \
		-DPLATFORM=Web \
		-DCMAKE_INSTALL_PREFIX=$(CURDIR)/deps/web
	$(CMAKE) --build build/raylib-web --target install

serve-web:
	emrun web

windows:
	gcc main.c -o breakout.exe \
		-Iinclude \
		-Llib \
		-lraylib \
		-lgdi32 -lwinmm -lopengl32


clean-web:
	rm -rf web
