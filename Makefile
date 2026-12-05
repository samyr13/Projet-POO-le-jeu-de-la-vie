# Makefile du jeu de la vie
#   make        compile le programme
#   make clean  supprime tout ce qui a été généré

# Compilateur et options de compilation
CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -g -I.

# Bibliothèques SFML, données à l'éditeur de liens (toujours à la fin)
LDLIBS   = -lsfml-graphics -lsfml-window -lsfml-system

# Nom du programme et dossiers qui contiennent le code
EXEC     = jeu_de_la_vie
DOSSIERS = etats jeu regles fichiers affichage tests
BUILD    = build

# Tous les .cpp du programme, et le .o correspondant à chacun dans build/
SOURCES  = main.cpp $(foreach d,$(DOSSIERS),$(wildcard $(d)/*.cpp))
OBJETS   = $(SOURCES:%.cpp=$(BUILD)/%.o)

all: $(EXEC)

# Édition de liens : on assemble tous les .o en un exécutable
$(EXEC): $(OBJETS)
	$(CXX) $(OBJETS) -o $@ $(LDLIBS)

# Compilation : chaque .cpp donne son propre .o
$(BUILD)/%.o: %.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -MMD -MP -c $< -o $@

# Dépendances vers les .h, générées par -MMD
-include $(OBJETS:.o=.d)

clean:
	rm -rf $(BUILD) $(EXEC)

.PHONY: all clean