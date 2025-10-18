TARGET = qn

all:
	clean $(TARGET)

$(TARGET): main.c
	gcc main.c -o $(TARGET)

clean: 
	@rm -rf $(TARGET)
