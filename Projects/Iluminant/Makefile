CC = g++
CPPFLAGS = -W -Wall -O2 -I$(HDRDIR)
RELEASE = -static-libgcc -static-libstdc++

OPT = -mwindows -municode
LDLIBS = 

SRCDIR = ../../../CommonUtils/src
HDRDIR = ../../../CommonUtils/include
OBJDIR = ../../../CommonUtils/obj

HDRS = $(notdir $(wildcard $(HDRDIR)/*.h))
SRCS = $(notdir $(wildcard $(SRCDIR)/*.cpp))
OBJS = $(patsubst %.cpp,%.o, $(SRCS))

OUT_OBJS = $(addprefix $(OBJDIR)/, $(OBJS))
OUT_RSRCS = $(addprefix $(RSRCDIR)/, $(RSRCS))

MAIN = main
TARGET = $(MAIN).exe

$(TARGET): main.cpp $(OUT_OBJS) $(OUT_RES)
	$(CC) $(RELEASE) $(CPPFLAGS) -o $@ $^ $(OPT) $(LDLIBS)

$(OBJDIR)/%.o: $(SRCDIR)/%.cpp
	$(CC) -c $< -o $@

clean:
	del $(OBJDIR)\*.exe
