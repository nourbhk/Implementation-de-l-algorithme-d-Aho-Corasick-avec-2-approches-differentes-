#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>

#define TEXT_LENGTH 5000000
#define WORD_COUNT 100

// Configuration
int alphabets[] = {2, 4, 20, 70};
int word_ranges[][2] = {{5, 15}, {15, 30}, {30, 60}};

double get_time() {
    struct timeval tv;
    gettimeofday(&tv, NULL);
    return tv.tv_sec + tv.tv_usec / 1000000.0;
}

double run_and_measure(const char *cmd) {
    double start = get_time();
    system(cmd);
    return get_time() - start;
}

int read_result(const char *filename) {
    FILE *f = fopen(filename, "r");
    if (!f) return -1;
    int result;
    if (fscanf(f, "%d", &result) != 1) {
        fclose(f);
        return -1;
    }
    fclose(f);
    return result;
}

int main() {
    system("mkdir -p data/textes data/mots results");
    
    // Ouvrir CSV
    FILE *csv = fopen("results/benchmark_results.csv", "w");
    if (!csv) {
        fprintf(stderr, "Erreur : impossible de créer results/benchmark_results.csv\n");
        return 1;
    }
    
    fprintf(csv, "alphabet,word_min,word_max,implementation,time_seconds,occurrences\n");
    
    char text_file[256], words_file[256], cmd[512], temp_out[256];
    double time_seconds;
    int occurrences;
    
    // Boucle principale
    for (int i = 0; i < 4; i++) {
        int alpha = alphabets[i];
        
        // Générer texte avec genere-texte
        snprintf(text_file, sizeof(text_file), "data/textes/texte_alpha%d.txt", alpha);
        snprintf(cmd, sizeof(cmd), "./genere-texte %d %d > %s 2>/dev/null", 
                 TEXT_LENGTH, alpha, text_file);
        system(cmd);
        
        for (int j = 0; j < 3; j++) {
            int min = word_ranges[j][0];
            int max = word_ranges[j][1];
            
            // Générer mots avec genere-mots
            snprintf(words_file, sizeof(words_file), "data/mots/mots_alpha%d_%d-%d.txt", 
                     alpha, min, max);
            snprintf(cmd, sizeof(cmd), "./genere-mots %d %d %d %d > %s 2>/dev/null", 
                     WORD_COUNT, min, max, alpha, words_file);
            system(cmd);
            
            // Test ac-matrice
            snprintf(temp_out, sizeof(temp_out), "results/temp_mat.txt");
            snprintf(cmd, sizeof(cmd), "./ac-matrice %s %s > %s 2>/dev/null", 
                     words_file, text_file, temp_out);
            time_seconds = run_and_measure(cmd);
            occurrences = read_result(temp_out);
            fprintf(csv, "%d,%d,%d,matrice,%.6f,%d\n", alpha, min, max, time_seconds, occurrences);
            fflush(csv);
            
            // Test ac-liste-chainee
            snprintf(temp_out, sizeof(temp_out), "results/temp_hash.txt");
            snprintf(cmd, sizeof(cmd), "./ac-liste-chainee %s %s > %s 2>/dev/null", 
                     words_file, text_file, temp_out);
            time_seconds = run_and_measure(cmd);
            occurrences = read_result(temp_out);
            fprintf(csv, "%d,%d,%d,liste-chainee,%.6f,%d\n", alpha, min, max, time_seconds, occurrences);
            fflush(csv);
        }
    }
    
    fclose(csv);
    
    // Nettoyage
    system("rm -f results/temp_*.txt");
    
    return 0;
}