CC = gcc
CFLAGS = -Wall -Wextra -O3 -Iinclude
LDFLAGS = 
SRC_DIR = src
OBJ_DIR = obj

# Executables (à la racine)
EXEC_GEN_TEXTE = genere-texte
EXEC_GEN_MOTS = genere-mots
EXEC_AC_MATRICE = ac-matrice
EXEC_AC_LISTE_CHAINEE = ac-liste-chainee
EXEC_BENCHMARK = benchmark

# Créer le dossier obj s'il n'existe pas
$(shell mkdir -p $(OBJ_DIR))

# Phony targets
.PHONY: all clean genere-texte genere-mots ac-matrice ac-liste-chainee

all: genere-texte genere-mots ac-matrice ac-liste-chainee benchmark

genere-texte: $(EXEC_GEN_TEXTE)
genere-mots: $(EXEC_GEN_MOTS)
ac-matrice: $(EXEC_AC_MATRICE)
ac-liste-chainee: $(EXEC_AC_LISTE_CHAINEE)
benchmark: $(EXEC_BENCHMARK)

# Build rules
$(EXEC_GEN_TEXTE): $(OBJ_DIR)/genere-texte.o
	$(CC) $(LDFLAGS) -o $@ $^

$(EXEC_GEN_MOTS): $(OBJ_DIR)/genere-mots.o
	$(CC) $(LDFLAGS) -o $@ $^

$(EXEC_AC_MATRICE): $(OBJ_DIR)/ac-matrice.o $(OBJ_DIR)/file.o
	$(CC) $(LDFLAGS) -o $@ $^

$(EXEC_AC_LISTE_CHAINEE): $(OBJ_DIR)/ac-liste-chainee.o $(OBJ_DIR)/file.o
	$(CC) $(LDFLAGS) -o $@ $^

$(EXEC_BENCHMARK): $(OBJ_DIR)/benchmark.o $(OBJ_DIR)/file.o
	$(CC) $(LDFLAGS) -o $@ $^

# Compilation rule
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	$(CC) $(CFLAGS) -c $< -o $@

# Clean rule
clean:
	rm -f $(OBJ_DIR)/*.o $(EXEC_GEN_TEXTE) $(EXEC_GEN_MOTS) $(EXEC_AC_MATRICE) $(EXEC_AC_LISTE_CHAINEE) $(EXEC_BENCHMARK)
	rm -f texte_a*.txt mots_a*.txt resultats_performance.csv
	rm -rf data/ results/