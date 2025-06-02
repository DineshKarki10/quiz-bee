# 1. Compiler and Flags

CC = gcc # Use the gcc compiler
CFLAGS = -Wall -Wextra #Enable all warnings, reduces errors
LIBS = -lao -lmpg123 -lpthread #Link the assigned libraries
INCLUDES = -Iinclude #Look for headers in include/

# 2. File Lists

SRC = $(wildcard src/*.c) # All .c files in src/
OBJ = $(SRC:.c = .o) # Convert .c into .o (object files)

# 3. Build targets i.e the player

Player: $(OBJ) # Final executable depends on objects
		$(CC) $(CFLAGS) -O $@ $^ $(LIBS)

%.o: %.c # To compile .c to .o
		$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

# 4. Utilities
clean:
		rm -f $(OBJ) player # Delete all build artifacts

.PHONY: clean # Mark 'clean' as non-file target