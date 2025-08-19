CC=g++
CPPFLAGS =-g --shared -fPIC 

LIBS=-lrtmidi -static-libstdc++

O=build
TD=tests
SRC_DIR=src
TARGET_LIB = emacs-rtmidi.so

all: emacs-rtmidi.so

emacs-rtmidi.so: $(O)/$(TARGET_LIB)
	mkdir -p build
	$(CC) $(CPPFLAGS) $(SRC_DIR)/emacs-rtmidi.cpp -o $(O)/emacs-rtmidi.so  $(LIBS)

.PHONY: test

test:
	emacs -Q -batch -L . $(LOADPATH) \
		-l $(TD)/test.el \
		-f ert-run-tests-batch-and-exit
