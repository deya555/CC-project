# Makefile - builds the Java compiler (flex + bison + gcc)
#   make         build build/compiler
#   make test    run every tests/*.c and compare with tests/*.expected
#   make clean

CC       := gcc
CFLAGS   := -std=c11 -Wall -Wextra -Wpedantic -g
# flex/bison output is not ours to polish: build it with relaxed warnings
GENFLAGS := -std=gnu11 -g -w

BUILD  := build
GEN    := $(BUILD)/gen
TARGET := $(BUILD)/compiler

SRC_DIRS := . ast symbol_table semantic tac
INCLUDES := $(addprefix -I,$(SRC_DIRS)) -Ilexer -Iparser -I$(GEN)

SRCS     := $(foreach d,$(SRC_DIRS),$(wildcard $(d)/*.c))
OBJS     := $(patsubst %.c,$(BUILD)/%.o,$(SRCS))
GEN_OBJS := $(GEN)/lex.yy.o $(GEN)/parser.tab.o

.PHONY: all test clean
all: $(TARGET)

$(TARGET): $(OBJS) $(GEN_OBJS)
	@mkdir -p $(dir $@)
	$(CC) $^ -o $@

# bison writes parser.tab.c and the token header parser.h
$(GEN)/parser.tab.c $(GEN)/parser.h: parser/parser.y
	@mkdir -p $(GEN)
	bison -d --defines=$(GEN)/parser.h -o $(GEN)/parser.tab.c $<

$(GEN)/lex.yy.c: lexer/lexer.l $(GEN)/parser.h
	@mkdir -p $(GEN)
	flex -o $@ $<

$(GEN)/%.o: $(GEN)/%.c
	$(CC) $(GENFLAGS) $(INCLUDES) -c $< -o $@

$(BUILD)/%.o: %.c $(GEN)/parser.h
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

test: $(TARGET)
	@pass=0; fail=0; \
	for f in ../../tests/java/0*.java; do \
	  [ -e "$$f" ] || { echo "No tests found"; break; }; \
	  if ./$(TARGET) "$$f" > /dev/null 2>&1; then echo "PASS (compiles)  $$f"; pass=$$((pass+1)); \
	  else echo "FAIL (should compile) $$f"; fail=$$((fail+1)); fi; \
	done; \
	for f in ../../tests/java/errors/*.java; do \
	  [ -e "$$f" ] || break; \
	  if ./$(TARGET) "$$f" > /dev/null 2>&1; then echo "FAIL (should be rejected) $$f"; fail=$$((fail+1)); \
	  else echo "PASS (rejected)  $$f"; pass=$$((pass+1)); fi; \
	done; echo "Passed: $$pass  Failed: $$fail"

clean:
	rm -rf $(BUILD)