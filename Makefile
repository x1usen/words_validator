CFLAGS = -std=gnu99

ifeq ($(DEBUG), 1)
	CFLAGS += -g -O1 -fsanitize=address
else
	CFLAGS += -O2 -DNDEBUG
endif


SRC = main.c types.c

all: words clean

words: $(SRC) types.h
	$(CC) $(CFLAGS) $(SRC) -o $@
clean:
	@rm -f *.o

.PHONY: clean
#
