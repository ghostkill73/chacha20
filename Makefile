CC	?= cc

CFLAGS	+= -Wall -Wextra -O3 -std=c99
LDFLAGS	+=

OUT		= a.out
SRCS	= chacha.c chacha_test.c
OBJS	= $(SRCS:.c=.o)

.PHONY: clean build

build: $(OBJS)
	$(CC) -o $(OUT) $(OBJS) $(LDFLAGS)

clean:
	@rm $(OUT) $(OBJS)
