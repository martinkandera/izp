#include <stdio.h>
#include <string.h>
#include <stdbool.h>

typedef struct {        //struktura v ktorej mame meno, ciso a res (ako vysledok, pouzivam pri vypise)
    char meno[150] ;
    char cislo[150];
    int  res;           //povodne bolo v plane urobit aj pokrocilejsie vyhladavanie ale nakoniec to nevyslo, malo to vypisovat od najviac sa zhodujucich sa az po najmenej (5 -> 1), no nakoniec to ostalo len pri strukture a bolo uz narocne zmenit sposob vyhodnocovania zhodnosti
} list;


int main(int argc, char* argv[]) {
    int pocet = 75 ;                //testovane s 75 kontaktmi -> mozna uprava podla toho s akymi velkymi zoznamami budeme planujeme pracovat (podmienka bola aspon 42, tak nechavam aby zvladlo 75)
    int poc = 0;
    int vypis = 0;
    bool zhoda;
    list zoznam[pocet];
    for (int g = 0; g < pocet; ++g) {       //kvoli overeniu ci nie je zadany text v seznam.txt moc dlhy, potom sa to vyhodnocuje, vlastne bud tam ostane 0 alebo sa to prepise na pridalekom mieste a vyhodnoti sa chyba
        for (int gg = 0; gg < 150; ++gg) {
            zoznam[g].meno[gg] = 0;
            zoznam[g].cislo[gg] = 0;
        }
    }

    while (scanf("%[^\n]\n", zoznam[poc].meno ) != EOF && scanf("%[^\n]\n", zoznam[poc].cislo) != EOF)
    {   zoznam[poc].res = 0;            //nacitanie do pola
        zoznam[poc].meno[strlen(zoznam[poc].meno ) -1 ] = '\0';
        zoznam[poc].cislo[strlen(zoznam[poc].cislo ) -1  ] = '\0';
        if (poc>=pocet){
            printf("Neplatny vstup!\n");        //ak je vela kontaktov
            return 1;
        }
        poc ++;
    }
    pocet = poc;

    for (int kk = 0; kk < pocet; ++kk) {
        if ((zoznam[kk].meno[103] != 0 || zoznam[kk].cislo[103] != 0 ) ){
            printf("Neplatny vstup!!\n");       //je tam nastaveny limit na maximum 103 znakov  s tym, ze pri prekroceni 103 to vypise error  - princip v poznamke na riadku 18
            return 1;
        }
    }

    if (argc < 2) {
            printf("Vysledky vyhladavania : \n");           //ak nie je zadany argument, tak vsetky kontakty vypise
            for (int j = 0; j < pocet; j++) {
                printf("%s , %s\n", zoznam[j].meno, zoznam[j].cislo);
            }
        return 0;
    }

    int i = 0;

        while (argv[1][i] != '\0') {
            if ('0' > argv[1][i] || argv[1][i] > '9') {
                printf("Zadany argument moze byt len cislo, ak chcete zapisat znak '+' pouzite '00'. \n");       //overenie, ci je argument platny
                return 1;
            }
            i++;
        }

    if (strlen(argv[1]) >= 101){        //kontrola dlzky argumentu
        printf("Neplatny vstup!!!\n");
        return 1;
    }

    //printf("Argument bol uspesne nacitany.\n");     //jedna sa o dizajnovy/zvyraznujuci prvok

    int dlzkaa;
    int poc2;
    dlzkaa = strlen(argv[1]);

    for (int v = 0; v < pocet ; v++){       //cyklus pre kontakt - "v"
        int dlzkac;                         // zistenie dlzky cisla
        dlzkac = strlen(zoznam[v].cislo);
        for (int vv = 0; vv < dlzkaa; vv++) {        //cyklus pre znak argumentu - "vv"
            for (int vvv = 0; vvv < dlzkac; vvv++) {        //cyklus pre znak v cisle - "vvv"
                //vysarg[v][vv] = -1;
                if(zoznam[v].cislo[vvv] == argv[1][vv] ){
                    poc2 = 0;
                    for (int vvvv = 0; vvvv < dlzkaa ; vvvv++){     //porovnavanie nasledujucich cisel
                       if (zoznam[v].cislo[vvvv + vvv] == argv[1][vvvv]){
                           poc2++;
                       }
                    }
                    if (poc2 == dlzkaa){
                        zoznam[v].res = 5;      //ak su vsetky podmienky splnene tak vyhodnoti ho ako platny vysledok
                    }
                }
            }
        }
    }
    int poc3;       //daju sa recyklovat aj ine premenne ale je to prehladnejsie takto
    for (int c = 0; c < pocet; ++c) {           //nasledujuca pasaz (riadoky 94-194) je defacto princip ako mozno vidiet na riadkoch 73-92 ale upgradnuty o to, aby hladalo zhodu v mene a je to obohatene o switch
        int dlzkam;
        dlzkam = strlen(zoznam[c].meno);
        for (int cc = 0; cc < dlzkaa; ++cc) {
            for (int ccc = 0; ccc < dlzkam; ++ccc) {
                zhoda = false;
                switch (argv[1][cc]) {
                    case '0':
                        if(zoznam[c].meno[ccc] == '+' || zoznam[c].meno[ccc] == '0')
                            zhoda = true;
                        break;
                    case '1':
                        if(zoznam[c].meno[ccc] == '1')
                            zhoda = true;
                        break;
                    case '2':
                        if(zoznam[c].meno[ccc] == 'A' || zoznam[c].meno[ccc] == 'B' || zoznam[c].meno[ccc] == 'C' || zoznam[c].meno[ccc] == 'a' || zoznam[c].meno[ccc] == 'b' || zoznam[c].meno[ccc] == 'c' || zoznam[c].meno[ccc] == '2')
                            zhoda = true;
                        break;
                    case '3':
                        if(zoznam[c].meno[ccc] == 'D' || zoznam[c].meno[ccc] == 'E' || zoznam[c].meno[ccc] == 'F' || zoznam[c].meno[ccc] == 'd' || zoznam[c].meno[ccc] == 'e' || zoznam[c].meno[ccc] == 'f' || zoznam[c].meno[ccc] == '3')
                            zhoda = true;
                        break;
                    case '4':
                        if(zoznam[c].meno[ccc] == 'G' || zoznam[c].meno[ccc] == 'H' || zoznam[c].meno[ccc] == 'I' || zoznam[c].meno[ccc] == 'g' || zoznam[c].meno[ccc] == 'h' || zoznam[c].meno[ccc] == 'i' || zoznam[c].meno[ccc] == '4')
                            zhoda = true;
                        break;
                    case '5':
                        if(zoznam[c].meno[ccc] == 'J' || zoznam[c].meno[ccc] == 'K' || zoznam[c].meno[ccc] == 'L' || zoznam[c].meno[ccc] == 'j' || zoznam[c].meno[ccc] == 'k' || zoznam[c].meno[ccc] == 'l' || zoznam[c].meno[ccc] == '5')
                            zhoda = true;
                        break;
                    case '6':
                        if(zoznam[c].meno[ccc] == 'M' || zoznam[c].meno[ccc] == 'N' || zoznam[c].meno[ccc] == 'O' || zoznam[c].meno[ccc] == 'm' || zoznam[c].meno[ccc] == 'n' || zoznam[c].meno[ccc] == 'o' || zoznam[c].meno[ccc] == '6')
                            zhoda = true;
                        break;
                    case '7':
                        if(zoznam[c].meno[ccc] == 'P' || zoznam[c].meno[ccc] == 'Q' || zoznam[c].meno[ccc] == 'R' || zoznam[c].meno[ccc] == 'S' || zoznam[c].meno[ccc] == 'p' || zoznam[c].meno[ccc] == 'q' || zoznam[c].meno[ccc] == 'r' || zoznam[c].meno[ccc] == 's' || zoznam[c].meno[ccc] == '7')
                            zhoda = true;
                        break;
                    case '8':
                        if(zoznam[c].meno[ccc] == 'T' || zoznam[c].meno[ccc] == 'U' || zoznam[c].meno[ccc] == 'V' || zoznam[c].meno[ccc] == 't' || zoznam[c].meno[ccc] == 'u' || zoznam[c].meno[ccc] == 'v' || zoznam[c].meno[ccc] == '8')
                            zhoda = true;
                        break;
                    case '9':
                        if(zoznam[c].meno[ccc] == 'W' || zoznam[c].meno[ccc] == 'X' || zoznam[c].meno[ccc] == 'Y' || zoznam[c].meno[ccc] == 'Z' || zoznam[c].meno[ccc] == 'w' || zoznam[c].meno[ccc] == 'x' || zoznam[c].meno[ccc] == 'y' || zoznam[c].meno[ccc] == 'z' || zoznam[c].meno[ccc] == '9')
                            zhoda = true;
                        break;
                }
                if(zhoda){
                    poc3 = 0;
                    for (int cccc = 0; cccc < dlzkaa ; cccc++){
                        switch (argv[1][cccc]) {
                            case '0':
                                if(zoznam[c].meno[cccc + ccc] == '+' || zoznam[c].meno[cccc + ccc] == '0')
                                    poc3++;
                                break;
                            case '1':
                                if(zoznam[c].meno[cccc + ccc] == '1')
                                    poc3++;
                                break;
                            case '2':
                                if(zoznam[c].meno[cccc + ccc] == 'A' || zoznam[c].meno[cccc + ccc] == 'B' || zoznam[c].meno[cccc + ccc] == 'C' || zoznam[c].meno[cccc + ccc] == 'a' || zoznam[c].meno[cccc + ccc] == 'b' || zoznam[c].meno[cccc + ccc] == 'c' || zoznam[c].meno[cccc + ccc] == '2')
                                    poc3++;
                                break;
                            case '3':
                                if(zoznam[c].meno[cccc + ccc] == 'D' || zoznam[c].meno[cccc + ccc] == 'E' || zoznam[c].meno[cccc + ccc] == 'F' || zoznam[c].meno[cccc + ccc] == 'd' || zoznam[c].meno[cccc + ccc] == 'e' || zoznam[c].meno[cccc + ccc] == 'f' || zoznam[c].meno[cccc + ccc] == '3')
                                    poc3++;
                                break;
                            case '4':
                                if(zoznam[c].meno[cccc + ccc] == 'G' || zoznam[c].meno[cccc + ccc] == 'H' || zoznam[c].meno[cccc + ccc] == 'I' || zoznam[c].meno[cccc + ccc] == 'g' || zoznam[c].meno[cccc + ccc] == 'h' || zoznam[c].meno[cccc + ccc] == 'i' || zoznam[c].meno[cccc + ccc] == '4')
                                    poc3++;
                                break;
                            case '5':
                                if(zoznam[c].meno[cccc + ccc] == 'J' || zoznam[c].meno[cccc + ccc] == 'K' || zoznam[c].meno[cccc + ccc] == 'L' || zoznam[c].meno[cccc + ccc] == 'j' || zoznam[c].meno[cccc + ccc] == 'k' || zoznam[c].meno[cccc + ccc] == 'l' || zoznam[c].meno[cccc + ccc] == '5')
                                    poc3++;
                                break;
                            case '6':
                                if(zoznam[c].meno[cccc + ccc] == 'M' || zoznam[c].meno[cccc + ccc] == 'N' || zoznam[c].meno[cccc + ccc] == 'O' || zoznam[c].meno[cccc + ccc] == 'm' || zoznam[c].meno[cccc + ccc] == 'n' || zoznam[c].meno[cccc + ccc] == 'o' || zoznam[c].meno[cccc + ccc] == '6')
                                    poc3++;
                                break;
                            case '7':
                                if(zoznam[c].meno[cccc + ccc] == 'P' || zoznam[c].meno[cccc + ccc] == 'Q' || zoznam[c].meno[cccc + ccc] == 'R' || zoznam[c].meno[cccc + ccc] == 'S' || zoznam[c].meno[cccc + ccc] == 'p' || zoznam[c].meno[cccc + ccc] == 'q' || zoznam[c].meno[cccc + ccc] == 'r' || zoznam[c].meno[cccc + ccc] == 's' || zoznam[c].meno[cccc + ccc] == '7')
                                    poc3++;
                                break;
                            case '8':
                                if(zoznam[c].meno[cccc + ccc] == 'T' || zoznam[c].meno[cccc + ccc] == 'U' || zoznam[c].meno[cccc + ccc] == 'V' || zoznam[c].meno[cccc + ccc] == 't' || zoznam[c].meno[cccc + ccc] == 'u' || zoznam[c].meno[cccc + ccc] == 'v' || zoznam[c].meno[cccc + ccc] == '8')
                                    poc3++;
                                break;
                            case '9':
                                if(zoznam[c].meno[cccc + ccc] == 'W' || zoznam[c].meno[cccc + ccc] == 'X' || zoznam[c].meno[cccc + ccc] == 'Y' || zoznam[c].meno[cccc + ccc] == 'Z' || zoznam[c].meno[cccc + ccc] == 'w' || zoznam[c].meno[cccc + ccc] == 'x' || zoznam[c].meno[cccc + ccc] == 'y' || zoznam[c].meno[cccc + ccc] == 'z' || zoznam[c].meno[cccc + ccc] == '9')
                                    poc3++;
                                break;
                        }
                    }
                    if (poc3 == dlzkaa){
                        zoznam[c].res = 5;      //ak su vsetky podmienky splnene tak vyhodnoti ho ako platny vysledok
                    }
                }
            }
        }
    }
    //printf("----------------------\nVysledky vyhladavania:\n\n");                   //jedna sa o dizajnovy/zvyraznujuci prvok
    for (int g = 5; g > 0 ; g--) {                                    //vypisanie z pola podla resoltu zostupne (podla toho ako moc sa podobaju)
        for (int gg = 0 ; gg < pocet ; ++gg){
            if (zoznam[gg].res == g){
                strcat(zoznam[gg].meno, " , ");
                strcat(zoznam[gg].meno , zoznam[gg].cislo);
                printf("%s\n", zoznam[gg].meno);
                vypis ++;
            }
        }
        /*if (g == 5)
        printf("-----------------------------------------------------------\n");       //v pripade pouzitia vrstvenia resoltu (.res)          //jedna sa o dizajnovy/zvyraznujuci prvok     */
    }
    if (vypis == 0){
        printf("Not found\n");                          //pripad ze nic nenajde
    }
    return 0;
}