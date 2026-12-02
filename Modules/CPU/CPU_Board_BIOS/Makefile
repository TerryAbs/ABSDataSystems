SYS = -DUSING_02

# Variables

RAMSTART = -d200
ROMSTART = -c8000 

ASM = WDC02AS
AFLAGS = -g -l $(SYS)
CC = WDC02CC
CFLAGS = -bs -lw -mu $(SYS)
LK = WDCLN
LFLAGS = $(ROMSTART) $(RAMSTART) -sz -sn -t -o 
LFLAGS1 = $(ROMSTART) $(RAMSTART) -g -hz -o
OBJ = main.obj IRQHandler.obj startup.obj DeviceDriver.obj CommDriver.obj
TARGET = bios
TARGET1 = bios1

# Default rule
all: $(TARGET)

# Rule to build the target
$(TARGET): $(OBJ)
#debug file.
	$(LK) $(LFLAGS) $(TARGET).bin $(OBJ) -lc -g -hz
	$(LK) $(LFLAGS1) $(TARGET1).bin $(OBJ) -lc
# S19 output file
	$(LK) $(LFLAGS) $(TARGET).S19 $(OBJ) -hm19 -lc
	WDCSYM -A -L -P $(TARGET1).sym > $(TARGET).dbg
	WDCOBJ main>objects.txt
	WDCDB


# Rule to compile main.obj
main.obj: main.c main.h data_types.h Structures.h CommDriver.h
	$(CC) $(CFLAGS) main.c

# Rule to compile IRQHandler.obj
IRQHandler.obj: IRQHandler.c IRQHandler.h data_types.h Structures.h
	$(CC) $(CFLAGS) IRQHandler.c


# Rule to compile DeviceDriver.obj
DeviceDriver.obj: DeviceDriver.c DeviceDriver.h Data_types.h Structures.h
	$(CC) $(CFLAGS) DeviceDriver.c

# Rule to compile CommDriver.obj
CommDriver.obj: CommDriver.c CommDriver.h Data_types.h Structures.h
	$(CC) $(CFLAGS) CommDriver.c

# Rule to compile startup.o
startup.obj: startup.asm
	$(ASM) $(AFLAGS) startup.asm


# Clean rule
clean:
	del bios.bin
	del *.lst 
	del *.TMP
	del bios.map 
	del bios.bin
	del *.tmp
	del *.obj
	del *.sym
	del *.s19
	del objects.txt
	del symbols.txt

