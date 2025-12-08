# --- Configurações ---
CXX      = g++
CXXFLAGS = -I include -Wall -O2
LDFLAGS  = -L lib -lfreeglut -lopengl32 -lglu32 -static

# --- Arquivos e Diretórios ---
SRC      = src/main.cpp src/Player.cpp src/Map.cpp src/Menu.cpp src/Hotbar.cpp
TARGET   = bin/jogo.exe

# --- Regras ---

# Regra padrão (apenas digitar 'make' ou 'mingw32-make')
all: $(TARGET)

# Regra de compilação
$(TARGET): $(SRC)
	$(CXX) $(SRC) -o $(TARGET) $(CXXFLAGS) $(LDFLAGS)

# Regra para compilar e rodar imediatamente
run: $(TARGET)
	./$(TARGET)

# Regra para limpar o executável (Windows)
clean:
	if exist bin\jogo.exe del bin\jogo.exe