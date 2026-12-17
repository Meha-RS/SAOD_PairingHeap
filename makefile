TARGET    = PairHeap
CC        = gcc
CFLAGS    = -Wall -Wextra -std=c99 -O2 -Iinc

SRC_DIR   = src
INC_DIR   = inc
OBJ_DIR   = obj
GRAPH_DIR = graph

SRCS = $(wildcard $(SRC_DIR)/*.c)
OBJS = $(patsubst $(SRC_DIR)/%.c, $(OBJ_DIR)/%.o, $(SRCS))

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(OBJS) -o $@

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c | $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

clean:
	rm -rf $(TARGET)
	rm -rf $(OBJ_DIR)
	rm -rf $(GRAPH_DIR)/plot_data.txt
	rm -rf plot1.png plot2.png plot3.png

run: $(TARGET)
	@clear
	./$(TARGET) | tee $(GRAPH_DIR)/plot_data.txt
	@$(MAKE) --no-print-directory plots

plots: $(GRAPH_DIR)/plot_data.txt
	cd $(GRAPH_DIR) && gnuplot plot1.gnu
	cd $(GRAPH_DIR) && gnuplot plot2.gnu
	cd $(GRAPH_DIR) && gnuplot plot3.gnu

rebuild: clean run

.PHONY: all clean run plots rebuild
