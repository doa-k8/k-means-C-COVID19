#include <stdio.h>
#include <math.h>

#define MAX 300
#define LEN 50

double calculer_distance(double x1, double y1, double x2, double y2);
int affecter_points(double x[], double y[], int n, double cx[], double cy[], int k, int groupe[]);
void mettre_a_jour_centres(double x[], double y[], int n, double cx[], double cy[], int k, int groupe[]);

int main(void){
    int n = 0, k, groupe[MAX];
    double x[MAX], y[MAX], cx[MAX], cy[MAX], inf, dec, gue;
    char nom[MAX][LEN], ligne[MAX];
    FILE *f = fopen("country-wise-COVID-cases.csv", "r");
    if (f == NULL){
        printf("Erreur : impossible d'ovrir le fichier.\n");
        return 1;
    }
    fgets(ligne, MAX, f);
    while (fscanf(f, " %49[^,],%lf,%lf,%lf,%lf,%lf", nom[n], &inf, &dec, &gue, &x[n], &y[n]) == 6 && n < MAX){
        groupe[n] = -1;
        n++;
    }
    fclose(f);
    printf("%d pays charges.\n", n);
    printf("Entrez le nombre de centres k :");
    scanf("%d", &k);
    for (int j = 0; j < k; j++){
        printf("centre %d :", j);
        scanf("%lf %lf", &cx[j], &cy[j]);
    }
    int changement;
    int tours = 0;
    do{
        changement = affecter_points(x, y, n, cx, cy, k, groupe);
        if(changement == 1){
            mettre_a_jour_centres(x, y, n, cx, cy, k, groupe);
        }
        tours++;

    }while(changement == 1);
    printf("\nConvergence atteinte en %d tour(s) !\n", tours);
    printf("\n---Centres finaux---\n");
    for(int j = 0; j < k; j++){
        printf("centre %d : (%.2f, %.2f)\n", j, cx[j], cy[j]);
    }
    for (int i = 0; i < n; i++){
        printf("%s = groupe %d\n", nom[i], groupe[i]);
    }
    return 0;
}
        
    double calculer_distance(double x1, double y1, double x2, double y2){
        return sqrt((x1 - x2) * (x1 - x2) + (y1 - y2) * (y1 - y2));
    }
    int affecter_points(double x[], double y[], int n, double cx[], double cy[], int k, int groupe[]){
        int changement = 0;
    
        
        for (int i = 0; i < n; i++){
            int meilleur = 0;
            double min_dist = calculer_distance(x[i], y[i], cx[0], cy[0]);
            for (int j = 1; j < k; j++){
                double d = calculer_distance(x[i], y[i], cx[j], cy[j]);
                if (d < min_dist){
                    min_dist = d;
                    meilleur = j;
                }
            }
            if (groupe[i] != meilleur){
                groupe[i] = meilleur;
                changement = 1;
            }
        }
        return changement;
    }
    void mettre_a_jour_centres(double x[], double y[], int n, double cx[], double cy[], int k, int groupe[]){
        double somme_x[MAX] = {0};
        double somme_y[MAX] = {0};
        int compteur[MAX] = {0};

        for(int i = 0; i < n; i++){
            int g = groupe[i];
            somme_x[g] += x[i];
            somme_y[g] += y[i];
            compteur[g]++;
        }
        for(int j = 0; j < k; j++){
            if(compteur[j] > 0){
                cx[j] = somme_x[j] / compteur[j];
                cy[j] = somme_y[j] / compteur[j];
            }
        }
    }       
