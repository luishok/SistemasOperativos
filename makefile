# 1. Variables de configuración
CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++17
TARGET = mi_programa

# 2. Archivos fuente
# Si NO tienes Proceso.cpp y todo está en el .h, déjalo solo como: SRCS = main.cpp
SRCS = main.cpp

# 3. Archivos objeto (generados automáticamente a partir de SRCS)
OBJS = $(SRCS:.cpp=.o)

# 4. Regla principal: compila el ejecutable
$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS)

# 5. Regla para compilar los archivos .o desde los .cpp de forma individual
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# 6. Regla para limpiar el directorio (borrar binarios)
clean:
	rm -f $(OBJS) $(TARGET)