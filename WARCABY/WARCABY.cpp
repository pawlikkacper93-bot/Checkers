#include <iostream>
#include <string>
#include <chrono>
#include <thread>
using namespace std;

class pole {
public:
    char kolor;
    char pionek;
    bool krolowa;
    bool wolne = true;
    int numerpl;
    int numergd;
    int numerostateczny;
    void czyWolne(bool obyWolne) {
        if (obyWolne != true) {
            kolor = pionek;
            wolne = false;
        }
        else {
            kolor = jakiKolor(numerpl, numergd);
            wolne = true;
        }
    }
    char jakiKolor(int numerekpl, int numerekgd) {
        if ((numerekpl % 2 != numerekgd % 2) && numerekgd % 2 == 0) {
            return '*';
        }
        else if ((numerekpl % 2 == numerekgd % 2) && numerekgd % 2 == 1) {
            return ' ';
        }
        else if ((numerekpl % 2 != numerekgd % 2) && numerekgd % 2 == 1) {
            return '*';
        }
        else {
            return ' ';
        }
    }

};

void szachownica(pole pola2[64]);
bool koniec(pole pola3[64], string& wygrany);

int main()
{
    int sprawdzany = 0;
    char pionekpl, ruszekpl[64];
    int pionpl, piongd, ruchpl[64], ruchgd[64], ktoryPion, ktoryRuch[64], kolejnosc = 1;
    string wygrana, kolej;
    bool powtorka = true;
    int legalneRuchy[300];
    int ktoregoLegalny = 0, ilosc;

    // initialize legalneRuchy to safe sentinel
    for (int i = 0; i < 300; ++i) legalneRuchy[i] = -1;

    //numeracja pól
    int polaStart2[16] = { 11, 31, 51, 71, 22, 42, 62, 82, 17, 37, 57, 77, 28, 48, 68, 88 };
    int polaStart3[16] = { 82, 35, 55, 73 };
    pole pola[64];
    pole przejscie;
    for (int i = 56, j = 1, z = 8; i >= 0; i++, j++) {
        pola[i].numerpl = j;
        pola[i].numergd = z;
        pola[i].numerostateczny = 10 * pola[i].numerpl + pola[i].numergd;
        if (j == 8) {
            z--;
            i = i - 16;
            j = 0;
        }
    }

    for (int i = 0; i < 64; i++) {
        pola[i].wolne = true;
    }
    //robimy start pozycje - 2 rzędy
    for (int i = 0; i < 64; i++) {
        bool chwilowy = false;
        for (int j = 0; j < 16; j++) {
            if (pola[i].numerostateczny == polaStart2[j]) {
                chwilowy = true;
                break;
            }
        }
        if (chwilowy) {
            if (pola[i].numergd < 3) {
                pola[i].pionek = 'b';
                pola[i].wolne = false;
            }
            else {
                pola[i].pionek = 'c';
                pola[i].wolne = false;
            }
        }
    }



    //zaczynamy
    do {
        // increased size and initialized ktoryZbity so no out-of-bounds writes happen
        int ktoryZbity[300];
        for (int i = 0; i < 300; ++i) ktoryZbity[i] = -1;
        int ktoregoBijemy = 0;
        if (kolejnosc % 2 == 1) {
            kolej = "bialego";
        }
        else {
            kolej = "czarnego";
        }


        //PION
        while (powtorka == true) {
            szachownica(pola);
            cout << endl;
            cout << "Ruch " << kolej << ", wybierz pionka(np: A2, G5) a nastepnie wybierz ruch(y) jaki(e) chcesz zrobic. Jezeli zmieniles zdanie i chcesz poruszyc innego pionka, zamiast ruchu wpisz literke 'I9': ";
            cin >> pionekpl >> piongd;
            system("cls");

            if (pionekpl == 'A') {
                pionpl = 1;
            }
            else if (pionekpl == 'B') {
                pionpl = 2;
            }
            else if (pionekpl == 'C') {
                pionpl = 3;
            }
            else if (pionekpl == 'D') {
                pionpl = 4;
            }
            else if (pionekpl == 'E') {
                pionpl = 5;
            }
            else if (pionekpl == 'F') {
                pionpl = 6;
            }
            else if (pionekpl == 'G') {
                pionpl = 7;
            }
            else {
                pionpl = 8;
            }

            //ustalamy wybranego piona
            for (int i = 0; i < 64; i++) {
                if (pola[i].numerpl == pionpl && pola[i].numergd == piongd) {
                    ktoryPion = i;
                    break;
                }
            }

            //sprawdzenie
            for (int i = 0; i < 4; i++) {
                if (pionekpl == 'A') {
                    pionpl = 1;
                }
                else if (pionekpl == 'B') {
                    pionpl = 2;
                }
                else if (pionekpl == 'C') {
                    pionpl = 3;
                }
                else if (pionekpl == 'D') {
                    pionpl = 4;
                }
                else if (pionekpl == 'E') {
                    pionpl = 5;
                }
                else if (pionekpl == 'F') {
                    pionpl = 6;
                }
                else if (pionekpl == 'G') {
                    pionpl = 7;
                }
                else {
                    pionpl = 8;
                }

                //ustalamy wybranego piona
                for (int j = 0; j < 64; j++) {
                    if (pola[j].numerpl == pionpl && pola[j].numergd == piongd) {
                        ktoryPion = j;
                        break;
                    }
                }
                bool prawdapl = false, prawdagd = false, prawdaBC = false;
                if (pionekpl == 'A' || pionekpl == 'B' || pionekpl == 'C' || pionekpl == 'D' || pionekpl == 'E' || pionekpl == 'F' || pionekpl == 'G' || pionekpl == 'H') {
                    prawdapl = true;
                }
                if (piongd <= 8 && piongd >= 1) {
                    prawdagd = true;;
                }
                if (kolej == "bialego" && prawdapl == true && prawdagd == true) {
                    if (pola[ktoryPion].pionek == 'B' || pola[ktoryPion].pionek == 'b') {
                        prawdaBC = true;
                    }
                }
                else if (kolej == "czarnego" && prawdapl == true && prawdagd == true) {
                    if (pola[ktoryPion].pionek == 'C' || pola[ktoryPion].pionek == 'c') {
                        prawdaBC = true;
                    }
                }
                if ((prawdagd == false || prawdapl == false || prawdaBC == false) && i < 3) {
                    szachownica(pola);
                    cout << endl;
                    cout << "Wybrano zlego pionka. Prosze ponownie wpisac pole: ";
                    cin >> pionekpl >> piongd;
                    system("cls");
                }
                else if ((prawdapl == false || prawdagd == false || prawdaBC == false) && i == 3) {
                    cout << "Przekroczono 3 proby. Zamykanie." << endl;
                    std::this_thread::sleep_for(std::chrono::seconds(3));
                    exit(0);
                }
                else {
                    break;
                }
            }

            //RUCH
            szachownica(pola);
            cout << endl;
            //dodaj, ze mozna dac tylo poprawna liczbe
            cout << "Wpisz ile ruchow chcesz zrobic: ";
            cin >> ilosc;
            system("cls");

            for (int j = 0; j < ilosc; j++) {
                szachownica(pola);
                cout << endl;
                cout << "Wybierz ruch(y): ";
                cin >> ruszekpl[j] >> ruchgd[j];
                system("cls");

                if (ruszekpl[j] == 'A') {
                    ruchpl[j] = 1;
                }
                else if (ruszekpl[j] == 'B') {
                    ruchpl[j] = 2;
                }
                else if (ruszekpl[j] == 'C') {
                    ruchpl[j] = 3;
                }
                else if (ruszekpl[j] == 'D') {
                    ruchpl[j] = 4;
                }
                else if (ruszekpl[j] == 'E') {
                    ruchpl[j] = 5;
                }
                else if (ruszekpl[j] == 'F') {
                    ruchpl[j] = 6;
                }
                else if (ruszekpl[j] == 'G') {
                    ruchpl[j] = 7;
                }
                else {
                    ruchpl[j] = 8;
                }

                if (ruszekpl[j] == 'I' && ruchgd[j] == 9) {
                    powtorka = true;
                    system("cls");
                }
                else {
                    powtorka = false;
                }
            }
        }

        for (int j = 0; j < ilosc; j++) {
            for (int i = 0; i < 64; i++) {
                if (pola[i].numerpl == ruchpl[j] && pola[i].numergd == ruchgd[j]) {
                    ktoryRuch[j] = i;
                    break;
                }
            }
        }

        //sprawdzenie
        for (int i = 0; i < 4; i++) {

            for (int z = 0; z < ilosc; z++) {
                if (ruszekpl[z] == 'A') {
                    ruchpl[z] = 1;
                }
                else if (ruszekpl[z] == 'B') {
                    ruchpl[z] = 2;
                }
                else if (ruszekpl[z] == 'C') {
                    ruchpl[z] = 3;
                }
                else if (ruszekpl[z] == 'D') {
                    ruchpl[z] = 4;
                }
                else if (ruszekpl[z] == 'E') {
                    ruchpl[z] = 5;
                }
                else if (ruszekpl[z] == 'F') {
                    ruchpl[z] = 6;
                }
                else if (ruszekpl[z] == 'G') {
                    ruchpl[z] = 7;
                }
                else {
                    ruchpl[z] = 8;
                }

                //ustalamy wybranego piona
                for (int j = 0; j < 64; j++) {
                    if (pola[j].numerpl == ruchpl[z] && pola[j].numergd == ruchgd[z]) {
                        ktoryRuch[z] = j;
                        break;
                    }
                }
            }


            //DODAC WIĘCEJ TYCH: for (int z = 0; z < ilosc; z++) - ŻEBY POPRAWIC TE RUCHY - CHCEMY ZROBIC W LATWIEJSZY SPOSOB MULTIPLE-MOVES

            //wprowadzić legalność ruchów
            bool kolejny2 = true;

            int o1, oW[64];

            if (pola[ktoryPion].pionek == 'b' || pola[ktoryPion].pionek == 'c') {
                if (ilosc == 1) {
                    if (kolej == "bialego") {
                        if (pola[ktoryRuch[0]].numergd - 1 == pola[ktoryPion].numergd) {
                            if ((pola[ktoryPion].numerpl - 1 > 0) && (pola[ktoryPion].numergd + 1 < 9)) {
                                o1 = ktoryPion + 7;
                                if (o1 >= 0 && o1 < 64) legalneRuchy[30] = pola[o1].numerostateczny;
                            }
                            if ((pola[ktoryPion].numerpl + 1 < 9) && (pola[ktoryPion].numergd + 1 < 9)) {
                                o1 = ktoryPion + 9;
                                if (o1 >= 0 && o1 < 64) legalneRuchy[31] = pola[o1].numerostateczny;
                            }
                        }
                        else if (pola[ktoryRuch[0]].numergd - 2 == pola[ktoryPion].numergd) {
                            {
                                int idx = ktoryPion + 7;
                                if (idx >= 0 && idx < 64 && pola[idx].wolne == false && (pola[idx].pionek == 'c' || pola[idx].pionek == 'C')) {
                                    if (30 >= 0 && 30 < 300) ktoryZbity[30] = idx;
                                }
                                idx = ktoryPion + 9;
                                if (idx >= 0 && idx < 64 && pola[idx].wolne == false && (pola[idx].pionek == 'c' || pola[idx].pionek == 'C')) {
                                    if (31 >= 0 && 31 < 300) ktoryZbity[31] = idx;
                                }
                            }
                            if ((pola[ktoryPion].numerpl - 2 > 0) && (pola[ktoryPion].numergd + 2 < 9) && ktoryZbity[30] >= 0) {
                                o1 = ktoryPion + 14;
                                if (o1 >= 0 && o1 < 64) legalneRuchy[30] = pola[o1].numerostateczny;
                            }
                            if ((pola[ktoryPion].numerpl + 2 < 9) && (pola[ktoryPion].numergd + 2 < 9) && ktoryZbity[31] >= 0) {
                                o1 = ktoryPion + 18;
                                if (o1 >= 0 && o1 < 64) legalneRuchy[31] = pola[o1].numerostateczny;
                            }
                        }
                    }
                    else {
                        if (pola[ktoryRuch[0]].numergd + 1 == pola[ktoryPion].numergd) {
                            if ((pola[ktoryPion].numerpl - 1 > 0) && (pola[ktoryPion].numergd - 1 > 0)) {
                                o1 = ktoryPion - 9;
                                if (o1 >= 0 && o1 < 64) legalneRuchy[30] = pola[o1].numerostateczny;
                            }
                            if ((pola[ktoryPion].numerpl + 1 < 9) && (pola[ktoryPion].numergd - 1 > 0)) {
                                o1 = ktoryPion - 7;
                                if (o1 >= 0 && o1 < 64) legalneRuchy[31] = pola[o1].numerostateczny;
                            }
                        }
                        else if (pola[ktoryRuch[0]].numergd + 2 == pola[ktoryPion].numergd) {
                            {
                                int idx = ktoryPion - 9;
                                if (idx >= 0 && idx < 64 && pola[idx].wolne == false && (pola[idx].pionek == 'b' || pola[idx].pionek == 'B')) {
                                    if (30 >= 0 && 30 < 300) ktoryZbity[30] = idx;
                                }
                                idx = ktoryPion - 7;
                                if (idx >= 0 && idx < 64 && pola[idx].wolne == false && (pola[idx].pionek == 'b' || pola[idx].pionek == 'B')) {
                                    if (31 >= 0 && 31 < 300) ktoryZbity[31] = idx;
                                }
                            }
                            if ((pola[ktoryPion].numerpl - 2 > 0) && (pola[ktoryPion].numergd - 2 > 0) && ktoryZbity[30] >= 0) {
                                o1 = ktoryPion - 18;
                                if (o1 >= 0 && o1 < 64) legalneRuchy[30] = pola[o1].numerostateczny;
                            }
                            if ((pola[ktoryPion].numerpl + 2 < 9) && (pola[ktoryPion].numergd - 2 > 0) && ktoryZbity[31] >= 0) {
                                o1 = ktoryPion - 14;
                                if (o1 >= 0 && o1 < 64) legalneRuchy[31] = pola[o1].numerostateczny;
                            }
                        }
                    }
                }
                else {
                    if (kolej == "bialego") {
                        for (int z = 0; z < ilosc && kolejny2 == true; z++) {
                            if (z == 0) {
                                if (pola[ktoryRuch[0]].numergd - 2 == pola[ktoryPion].numergd) {
                                    {
                                        int idx = ktoryPion + 7;
                                        if (idx >= 0 && idx < 64 && pola[idx].wolne == false && (pola[idx].pionek == 'c' || pola[idx].pionek == 'C')) {
                                            if (1 >= 0 && 1 < 300) ktoryZbity[1] = idx;
                                        }
                                        idx = ktoryPion + 9;
                                        if (idx >= 0 && idx < 64 && pola[idx].wolne == false && (pola[idx].pionek == 'c' || pola[idx].pionek == 'C')) {
                                            if (2 >= 0 && 2 < 300) ktoryZbity[2] = idx;
                                        }
                                    }
                                    if ((pola[ktoryPion].numerpl - 2 > 0) && (pola[ktoryPion].numergd + 2 < 9) && ktoryZbity[1] > 0) {
                                        o1 = ktoryPion + 14;
                                        if (o1 >= 0 && o1 < 64) legalneRuchy[1] = pola[o1].numerostateczny;
                                    }
                                    if ((pola[ktoryPion].numerpl + 2 < 9) && (pola[ktoryPion].numergd + 2 < 9) && ktoryZbity[2] > 0) {
                                        o1 = ktoryPion + 18;
                                        if (o1 >= 0 && o1 < 64) legalneRuchy[2] = pola[o1].numerostateczny;
                                    }
                                }

                            }
                            else {
                                if (pola[ktoryRuch[z]].numergd - 2 == pola[ktoryRuch[z - 1]].numergd) {
                                    {
                                        int idx = ktoryRuch[z - 1] + 7;
                                        if (idx >= 0 && idx < 64 && pola[idx].wolne == false && (pola[idx].pionek == 'c' || pola[idx].pionek == 'C')) {
                                            int left = z + 10;
                                            if (left >= 0 && left < 300) ktoryZbity[left] = idx;
                                        }
                                        idx = ktoryRuch[z - 1] + 9;
                                        if (idx >= 0 && idx < 64 && pola[idx].wolne == false && (pola[idx].pionek == 'c' || pola[idx].pionek == 'C')) {
                                            int left = z + 30;
                                            if (left >= 0 && left < 300) ktoryZbity[left] = idx;
                                        }
                                    }
                                    if ((pola[ktoryRuch[z - 1]].numerpl - 2 > 0) && (pola[ktoryRuch[z - 1]].numergd + 2 < 9) && ktoryZbity[z + 10] >= 0) {
                                        o1 = ktoryRuch[z - 1] + 14;
                                        if (o1 >= 0 && o1 < 64) legalneRuchy[z + 10] = pola[o1].numerostateczny;
                                    }
                                    if ((pola[ktoryRuch[z - 1]].numerpl + 2 < 9) && (pola[ktoryRuch[z - 1]].numergd + 2 < 9) && ktoryZbity[z + 30] >= 0) {
                                        o1 = ktoryRuch[z - 1] + 18;
                                        if (o1 >= 0 && o1 < 64) legalneRuchy[z + 30] = pola[o1].numerostateczny;
                                    }
                                }
                            }
                        }
                    }
                    else {
                        for (int h = 0; h < ilosc && kolejny2 == true; h++) {
                            if (h == 0) {
                                if (pola[ktoryRuch[0]].numergd + 2 == pola[ktoryPion].numergd) {
                                    {
                                        int idx = ktoryPion - 9;
                                        if (idx >= 0 && idx < 64 && pola[idx].wolne == false && (pola[idx].pionek == 'b' || pola[idx].pionek == 'B')) {
                                            if (1 >= 0 && 1 < 300) ktoryZbity[1] = idx;
                                        }
                                        idx = ktoryPion - 7;
                                        if (idx >= 0 && idx < 64 && pola[idx].wolne == false && (pola[idx].pionek == 'b' || pola[idx].pionek == 'B')) {
                                            if (2 >= 0 && 2 < 300) ktoryZbity[2] = idx;
                                        }
                                    }
                                    if ((pola[ktoryPion].numerpl - 2 > 0) && (pola[ktoryPion].numergd - 2 > 0) && ktoryZbity[1] > 0) {
                                        o1 = ktoryPion - 18;
                                        if (o1 >= 0 && o1 < 64) legalneRuchy[1] = pola[o1].numerostateczny;
                                    }
                                    if ((pola[ktoryPion].numerpl + 2 < 9) && (pola[ktoryPion].numergd - 2 > 0) && ktoryZbity[2] > 0) {
                                        o1 = ktoryPion - 14;
                                        if (o1 >= 0 && o1 < 64) legalneRuchy[2] = pola[o1].numerostateczny;
                                    }
                                }

                            }
                            else {
                                if (pola[ktoryRuch[h]].numergd + 2 == pola[ktoryRuch[h - 1]].numergd) {
                                    {
                                        int idx = ktoryRuch[h - 1] - 9;
                                        if (idx >= 0 && idx < 64 && pola[idx].wolne == false && (pola[idx].pionek == 'b' || pola[idx].pionek == 'B')) {
                                            int left = h + 10;
                                            if (left >= 0 && left < 300) ktoryZbity[left] = idx;
                                        }
                                        idx = ktoryRuch[h - 1] - 7;
                                        if (idx >= 0 && idx < 64 && pola[idx].wolne == false && (pola[idx].pionek == 'b' || pola[idx].pionek == 'B')) {
                                            int left = h + 30;
                                            if (left >= 0 && left < 300) ktoryZbity[left] = idx;
                                        }
                                    }
                                    if ((pola[ktoryRuch[h - 1]].numerpl - 2 > 0) && (pola[ktoryRuch[h - 1]].numergd - 2 > 0) && ktoryZbity[h + 10] > 0) {
                                        o1 = ktoryRuch[h - 1] - 18;
                                        if (o1 >= 0 && o1 < 64) legalneRuchy[h + 10] = pola[o1].numerostateczny;
                                    }
                                    if ((pola[ktoryRuch[h - 1]].numerpl + 2 < 9) && (pola[ktoryRuch[h - 1]].numergd - 2 > 0) && ktoryZbity[h + 30] > 0) {
                                        o1 = ktoryRuch[h - 1] - 14;
                                        if (o1 >= 0 && o1 < 64) legalneRuchy[h + 30] = pola[o1].numerostateczny;
                                    }
                                }
                            }
                        }
                    }
                }
            }
            else if (pola[ktoryPion].pionek == 'B' || pola[ktoryPion].pionek == 'C') {
                if (ilosc == 1) {
                    int e = 0;
                    int temp1 = pola[ktoryPion].numerostateczny, temp2 = pola[ktoryPion].numerostateczny, temp3 = pola[ktoryPion].numerostateczny, temp4 = pola[ktoryPion].numerostateczny;
                    int ltem1 = -1, ltem2 = -1, ltem3 = -1, ltem4 = -1;
                    bool tem1 = true, tem2 = true, tem3 = true, tem4 = true;
                    int counter1 = 0, counter2 = 0, counter3 = 0, counter4 = 0;
                    for (int f = 0; f < 7 && tem1 == true && counter1 < 3; f++) {
                        temp1 = temp1 + 11;
                        for (int o = 0; o < 64; o++) {
                            if (pola[o].numerostateczny == temp1) {
                                ltem1 = o;
                            }
                        }
                        if (ltem1 >= 0 && ltem1 < 64) {
                            if (pola[ktoryPion].pionek == 'B' && (pola[ltem1].pionek == 'c' || pola[ltem1].pionek == 'C') && counter1 < 2) {
                                counter1++;
                                if (pola[ktoryRuch[0]].numergd > pola[ktoryPion].numergd && pola[ktoryRuch[0]].numerpl > pola[ktoryPion].numerpl && counter1 < 2) {
                                    if (0 >= 0 && 0 < 300) ktoryZbity[0] = ltem1;
                                }
                            }
                            else if (pola[ktoryPion].pionek == 'C' && (pola[ltem1].pionek == 'b' || pola[ltem1].pionek == 'B') && counter1 < 2) {
                                counter1++;
                                if (pola[ktoryRuch[0]].numergd > pola[ktoryPion].numergd && pola[ktoryRuch[0]].numerpl > pola[ktoryPion].numerpl && counter1 < 2) {
                                    if (0 >= 0 && 0 < 300) ktoryZbity[0] = ltem1;
                                }
                            }
                            if (counter1 < 2) {
                                if (temp1 < 89 && temp1 > 10 && (temp1 % 10) < 9 && (temp1 % 10) > 0) {
                                    if (pola[ltem1].wolne == true) {
                                        if (e >= 0 && e < 300) legalneRuchy[e] = temp1;
                                        e++;
                                    }
                                    else {
                                        if (pola[ktoryPion].pionek == 'B' && (pola[ltem1].pionek == 'b' || pola[ltem1].pionek == 'B')) {
                                            tem1 = false;
                                        }
                                        else if (pola[ktoryPion].pionek == 'C' && (pola[ltem1].pionek == 'c' || pola[ltem1].pionek == 'C')) {
                                            tem1 = false;
                                        }
                                    }
                                }
                                else {
                                    tem1 = false;
                                }
                            }
                            else {
                                tem1 = false;
                            }
                        }
                        else {
                            tem1 = false;
                        }
                    }
                    for (int f = 0; f < 7 && tem2 == true && counter2 < 3; f++) {
                        temp2 = temp2 - 9;
                        for (int o = 0; o < 64; o++) {
                            if (pola[o].numerostateczny == temp2) {
                                ltem2 = o;
                            }
                        }
                        if (ltem2 >= 0 && ltem2 < 64) {
                            if (pola[ktoryPion].pionek == 'B' && (pola[ltem2].pionek == 'c' || pola[ltem2].pionek == 'C') && counter2 < 2) {
                                counter2++;
                                if (pola[ktoryRuch[0]].numergd < pola[ktoryPion].numergd && pola[ktoryRuch[0]].numerpl > pola[ktoryPion].numerpl && counter2 < 2) {
                                    if (1 >= 0 && 1 < 300) ktoryZbity[1] = ltem2;
                                }
                            }
                            else if (pola[ktoryPion].pionek == 'C' && (pola[ltem2].pionek == 'b' || pola[ltem2].pionek == 'B') && counter2 < 2) {
                                counter2++;
                                if (pola[ktoryRuch[0]].numergd < pola[ktoryPion].numergd && pola[ktoryRuch[0]].numerpl > pola[ktoryPion].numerpl && counter2 < 2) {
                                    if (1 >= 0 && 1 < 300) ktoryZbity[1] = ltem2;
                                }
                            }
                            if (counter2 < 2) {
                                if (temp2 < 89 && temp2 > 10 && (temp2 % 10) < 9 && (temp2 % 10) > 0) {
                                    if (pola[ltem2].wolne == true) {
                                        if (e >= 0 && e < 300) legalneRuchy[e] = temp2;
                                        e++;
                                    }
                                    else {
                                        if (pola[ktoryPion].pionek == 'B' && (pola[ltem2].pionek == 'b' || pola[ltem2].pionek == 'B')) {
                                            tem2 = false;
                                        }
                                        else if (pola[ktoryPion].pionek == 'C' && (pola[ltem2].pionek == 'c' || pola[ltem2].pionek == 'C')) {
                                            tem2 = false;
                                        }
                                    }
                                }
                                else {
                                    tem2 = false;
                                }
                            }
                            else {
                                tem2 = false;
                            }
                        }
                        else {
                            tem2 = false;
                        }
                    }
                    for (int f = 0; f < 7 && tem3 == true && counter3 < 3; f++) {
                        temp3 = temp3 - 11;
                        for (int o = 0; o < 64; o++) {
                            if (pola[o].numerostateczny == temp3) {
                                ltem3 = o;
                            }
                        }
                        if (ltem3 >= 0 && ltem3 < 64) {
                            if (pola[ktoryPion].pionek == 'B' && (pola[ltem3].pionek == 'c' || pola[ltem3].pionek == 'C') && counter3 < 2) {
                                counter3++;
                                if (pola[ktoryRuch[0]].numergd < pola[ktoryPion].numergd && pola[ktoryRuch[0]].numerpl < pola[ktoryPion].numerpl && counter3 < 2) {
                                    if (2 >= 0 && 2 < 300) ktoryZbity[2] = ltem3;
                                }
                            }
                            if (pola[ktoryPion].pionek == 'C' && (pola[ltem3].pionek == 'b' || pola[ltem3].pionek == 'B') && counter3 < 2) {
                                counter3++;
                                if (pola[ktoryRuch[0]].numergd < pola[ktoryPion].numergd && pola[ktoryRuch[0]].numerpl < pola[ktoryPion].numerpl && counter3 < 2) {
                                    if (2 >= 0 && 2 < 300) ktoryZbity[2] = ltem3;
                                }
                            }
                            if (counter3 < 2) {
                                if (temp3 < 89 && temp3 > 10 && (temp3 % 10) < 9 && (temp3 % 10) > 0) {
                                    if (pola[ltem3].wolne == true) {
                                        if (e >= 0 && e < 300) legalneRuchy[e] = temp3;
                                        e++;
                                    }
                                    else {
                                        if (pola[ktoryPion].pionek == 'B' && (pola[ltem3].pionek == 'b' || pola[ltem3].pionek == 'B')) {
                                            tem3 = false;
                                        }
                                        else if (pola[ktoryPion].pionek == 'C' && (pola[ltem3].pionek == 'c' || pola[ltem3].pionek == 'C')) {
                                            tem3 = false;
                                        }
                                    }
                                }
                                else {
                                    tem3 = false;
                                }
                            }
                            else {
                                tem3 = false;
                            }
                        }
                        else {
                            tem3 = false;
                        }
                    }
                    for (int f = 0; f < 7 && tem4 == true && counter4 < 3; f++) {
                        temp4 = temp4 + 9;
                        for (int o = 0; o < 64; o++) {
                            if (pola[o].numerostateczny == temp4) {
                                ltem4 = o;
                            }
                        }
                        if (ltem4 >= 0 && ltem4 < 64) {
                            if (pola[ktoryPion].pionek == 'B' && (pola[ltem4].pionek == 'c' || pola[ltem4].pionek == 'C') && counter4 < 2) {
                                counter4++;
                                if (pola[ktoryRuch[0]].numergd > pola[ktoryPion].numergd && pola[ktoryRuch[0]].numerpl < pola[ktoryPion].numerpl && counter4 < 2) {
                                    if (3 >= 0 && 3 < 300) ktoryZbity[3] = ltem4;
                                }
                            }
                            else if (pola[ktoryPion].pionek == 'C' && (pola[ltem4].pionek == 'b' || pola[ltem4].pionek == 'B') && counter4 < 2) {
                                counter4++;
                                if (pola[ktoryRuch[0]].numergd > pola[ktoryPion].numergd && pola[ktoryRuch[0]].numerpl < pola[ktoryPion].numerpl && counter4 < 2) {
                                    if (3 >= 0 && 3 < 300) ktoryZbity[3] = ltem4;
                                }
                            }
                            if (counter4 < 2) {
                                if (temp4 < 89 && temp4 > 10 && (temp4 % 10) < 9 && (temp4 % 10) > 0) {
                                    if (pola[ltem4].wolne == true) {
                                        if (e >= 0 && e < 300) legalneRuchy[e] = temp4;
                                        e++;
                                    }
                                    else {
                                        if (pola[ktoryPion].pionek == 'B' && (pola[ltem4].pionek == 'b' || pola[ltem4].pionek == 'B')) {
                                            tem4 = false;
                                        }
                                        else if (pola[ktoryPion].pionek == 'C' && (pola[ltem4].pionek == 'c' || pola[ltem4].pionek == 'C')) {
                                            tem4 = false;
                                        }
                                    }
                                }
                                else {
                                    tem4 = false;
                                }
                            }
                            else {
                                tem4 = false;
                            }
                        }
                        else {
                            tem4 = false;
                        }
                    }
                }
                else {
                    int e1 = 0, e2 = 0, e3 = 0, e4 = 0;
                    for (int z = 0; z < ilosc; z++) {
                        if (z == 0) {
                            int e = 0;
                            int temp1 = pola[ktoryPion].numerostateczny, temp2 = pola[ktoryPion].numerostateczny, temp3 = pola[ktoryPion].numerostateczny, temp4 = pola[ktoryPion].numerostateczny;
                            int ltem1 = -1, ltem2 = -1, ltem3 = -1, ltem4 = -1;
                            bool tem1 = true, tem2 = true, tem3 = true, tem4 = true;
                            int counter1 = 0, counter2 = 0, counter3 = 0, counter4 = 0;
                            for (int f = 0; f < 7 && tem1 == true && counter1 < 3; f++) {
                                temp1 = temp1 + 11;
                                for (int o = 0; o < 64; o++) {
                                    if (pola[o].numerostateczny == temp1) {
                                        ltem1 = o;
                                    }
                                }
                                if (ltem1 >= 0 && ltem1 < 64) {
                                    if (pola[ktoryPion].pionek == 'B' && (pola[ltem1].pionek == 'c' || pola[ltem1].pionek == 'C') && counter1 < 2) {
                                        counter1++;
                                        if (counter1 < 2) {
                                            if (0 >= 0 && 0 < 300) ktoryZbity[0] = ltem1;
                                        }
                                    }
                                    else if (pola[ktoryPion].pionek == 'C' && (pola[ltem1].pionek == 'b' || pola[ltem1].pionek == 'B') && counter1 < 2) {
                                        counter1++;
                                        if (counter1 < 2) {
                                            if (0 >= 0 && 0 < 300) ktoryZbity[0] = ltem1;
                                        }
                                    }
                                    if (counter1 < 2) {
                                        if (temp1 < 89 && temp1 > 10 && (temp1 % 10) < 9 && (temp1 % 10) > 0) {
                                            if (pola[ltem1].wolne == true) {
                                                if (e >= 0 && e < 300) legalneRuchy[e] = temp1;
                                                e++;
                                            }
                                            else {
                                                if (pola[ktoryPion].pionek == 'B' && (pola[ltem1].pionek == 'b' || pola[ltem1].pionek == 'B')) {
                                                    tem1 = false;
                                                }
                                                else if (pola[ktoryPion].pionek == 'C' && (pola[ltem1].pionek == 'c' || pola[ltem1].pionek == 'C')) {
                                                    tem1 = false;
                                                }
                                            }
                                        }
                                        else {
                                            tem1 = false;
                                        }
                                    }
                                    else {
                                        tem1 = false;
                                    }
                                }
                                else {
                                    tem1 = false;
                                }
                            }
                            for (int f = 0; f < 7 && tem2 == true && counter2 < 3; f++) {
                                temp2 = temp2 - 9;
                                for (int o = 0; o < 64; o++) {
                                    if (pola[o].numerostateczny == temp2) {
                                        ltem2 = o;
                                    }
                                }
                                if (ltem2 >= 0 && ltem2 < 64) {
                                    if (pola[ktoryPion].pionek == 'B' && (pola[ltem2].pionek == 'c' || pola[ltem2].pionek == 'C') && counter2 < 2) {
                                        counter2++;
                                        if (counter2 < 2) {
                                            if (1 >= 0 && 1 < 300) ktoryZbity[1] = ltem2;
                                        }
                                    }
                                    else if (pola[ktoryPion].pionek == 'C' && (pola[ltem2].pionek == 'b' || pola[ltem2].pionek == 'B') && counter2 < 2) {
                                        counter2++;
                                        if (counter2 < 2) {
                                            if (1 >= 0 && 1 < 300) ktoryZbity[1] = ltem2;
                                        }
                                    }
                                    if (counter2 < 2) {
                                        if (temp2 < 89 && temp2 > 10 && (temp2 % 10) < 9 && (temp2 % 10) > 0) {
                                            if (pola[ltem2].wolne == true) {
                                                if (e >= 0 && e < 300) legalneRuchy[e] = temp2;
                                                e++;
                                            }
                                            else {
                                                if (pola[ktoryPion].pionek == 'B' && (pola[ltem2].pionek == 'b' || pola[ltem2].pionek == 'B')) {
                                                    tem2 = false;
                                                }
                                                else if (pola[ktoryPion].pionek == 'C' && (pola[ltem2].pionek == 'c' || pola[ltem2].pionek == 'C')) {
                                                    tem2 = false;
                                                }
                                            }
                                        }
                                        else {
                                            tem2 = false;
                                        }
                                    }
                                    else {
                                        tem2 = false;
                                    }
                                }
                                else {
                                    tem2 = false;
                                }
                            }
                            for (int f = 0; f < 7 && tem3 == true && counter3 < 3; f++) {
                                temp3 = temp3 - 11;
                                for (int o = 0; o < 64; o++) {
                                    if (pola[o].numerostateczny == temp3) {
                                        ltem3 = o;
                                    }
                                }
                                if (ltem3 >= 0 && ltem3 < 64) {
                                    if (pola[ktoryPion].pionek == 'B' && (pola[ltem3].pionek == 'c' || pola[ltem3].pionek == 'C') && counter3 < 2) {
                                        counter3++;
                                        if (counter3 < 2) {
                                            if (2 >= 0 && 2 < 300) ktoryZbity[2] = ltem3;
                                        }
                                    }
                                    if (pola[ktoryPion].pionek == 'C' && (pola[ltem3].pionek == 'b' || pola[ltem3].pionek == 'B') && counter3 < 2) {
                                        counter3++;
                                        if (counter3 < 2) {
                                            if (2 >= 0 && 2 < 300) ktoryZbity[2] = ltem3;
                                        }
                                    }
                                    if (counter3 < 2) {
                                        if (temp3 < 89 && temp3 > 10 && (temp3 % 10) < 9 && (temp3 % 10) > 0) {
                                            if (pola[ltem3].wolne == true) {
                                                if (e >= 0 && e < 300) legalneRuchy[e] = temp3;
                                                e++;
                                            }
                                            else {
                                                if (pola[ktoryPion].pionek == 'B' && (pola[ltem3].pionek == 'b' || pola[ltem3].pionek == 'B')) {
                                                    tem3 = false;
                                                }
                                                else if (pola[ktoryPion].pionek == 'C' && (pola[ltem3].pionek == 'c' || pola[ltem3].pionek == 'C')) {
                                                    tem3 = false;
                                                }
                                            }
                                        }
                                        else {
                                            tem3 = false;
                                        }
                                    }
                                    else {
                                        tem3 = false;
                                    }
                                }
                                else {
                                    tem3 = false;
                                }
                            }
                            for (int f = 0; f < 7 && tem4 == true && counter4 < 3; f++) {
                                temp4 = temp4 + 9;
                                for (int o = 0; o < 64; o++) {
                                    if (pola[o].numerostateczny == temp4) {
                                        ltem4 = o;
                                    }
                                }
                                if (ltem4 >= 0 && ltem4 < 64) {
                                    if (pola[ktoryPion].pionek == 'B' && (pola[ltem4].pionek == 'c' || pola[ltem4].pionek == 'C') && counter4 < 2) {
                                        counter4++;
                                        if (counter4 < 2) {
                                            if (3 >= 0 && 3 < 300) ktoryZbity[3] = ltem4;
                                        }
                                    }
                                    else if (pola[ktoryPion].pionek == 'C' && (pola[ltem4].pionek == 'b' || pola[ltem4].pionek == 'B') && counter4 < 2) {
                                        counter4++;
                                        if (counter4 < 2) {
                                            if (3 >= 0 && 3 < 300) ktoryZbity[3] = ltem4;
                                        }
                                    }
                                    if (counter4 < 2) {
                                        if (temp4 < 89 && temp4 > 10 && (temp4 % 10) < 9 && (temp4 % 10) > 0) {
                                            if (pola[ltem4].wolne == true) {
                                                if (e >= 0 && e < 300) legalneRuchy[e] = temp4;
                                                e++;
                                            }
                                            else {
                                                if (pola[ktoryPion].pionek == 'B' && (pola[ltem4].pionek == 'b' || pola[ltem4].pionek == 'B')) {
                                                    tem4 = false;
                                                }
                                                else if (pola[ktoryPion].pionek == 'C' && (pola[ltem4].pionek == 'c' || pola[ltem4].pionek == 'C')) {
                                                    tem4 = false;
                                                }
                                            }
                                        }
                                        else {
                                            tem4 = false;
                                        }
                                    }
                                    else {
                                        tem4 = false;
                                    }
                                }
                                else {
                                    tem4 = false;
                                }
                            }
                        }
                        else {

                            int temp1[16], temp2[16], temp3[16], temp4[16], ltem1[16], ltem2[16], ltem3[16], ltem4[16], counter1, counter2, counter3, counter4;
                            bool tem1, tem2, tem3, tem4;
                            //ustalanie wartości tych zmiennych
                            int k = 0;
                            for (int l = 0; l < ilosc; l++) {
                                temp1[l] = pola[ktoryRuch[l]].numerostateczny;
                                temp2[l] = pola[ktoryRuch[l]].numerostateczny;
                                temp3[l] = pola[ktoryRuch[l]].numerostateczny;
                                temp4[l] = pola[ktoryRuch[l]].numerostateczny;
                                ltem1[l] = -1;
                                ltem2[l] = -1;
                                ltem3[l] = -1;
                                ltem4[l] = -1;
                                counter1 = 0;
                                counter2 = 0;
                                counter3 = 0;
                                counter4 = 0;
                                tem1 = true;
                                tem2 = true;
                                tem3 = true;
                                tem4 = true;
                            }
                            int m = z - 1;
                            for (int f = 0, p = 0; f < 7 && tem1 == true && counter1 < 3 && temp1[m - f] < 89 && temp1[m - f] > 10; f++, m++, p++) {
                                temp1[m - f] = temp1[m - f] + 11;
                                for (int o = 0; o < 64; o++) {
                                    if (pola[o].numerostateczny == temp1[m - f]) {
                                        ltem1[m - f] = o;
                                    }
                                }
                                if (ltem1[m - f] >= 0 && ltem1[m - f] < 64 && (pola[ktoryPion].pionek == 'B' && (pola[ltem1[m - f]].pionek == 'c' || pola[ltem1[m - f]].pionek == 'C')) && counter1 < 2) {
                                    counter1++;
                                    if (counter1 < 2) {
                                        int idx = 4 + f + m;
                                        if (idx >= 0 && idx < 300) ktoryZbity[idx] = ltem1[m - f];
                                    }
                                }
                                else if (ltem1[m - f] >= 0 && ltem1[m - f] < 64 && (pola[ktoryPion].pionek == 'C' && (pola[ltem1[m - f]].pionek == 'b' || pola[ltem1[m - f]].pionek == 'B')) && counter1 < 2) {
                                    counter1++;
                                    if (counter1 < 2) {
                                        int idx = 4 + f + m;
                                        if (idx >= 0 && idx < 300) ktoryZbity[idx] = ltem1[m - f];
                                    }
                                }
                                if (counter1 == 1 && ltem1[m - f] >= 0 && ltem1[m - f] < 64 && pola[ltem1[m - f]].wolne == true) {
                                    if (temp1[m - f] < 89 && temp1[m - f] > 10 && (temp1[m - f] % 10) < 9 && (temp1[m - f] % 10) > 0) {
                                        int idxRes = e1 + 64 + k;
                                        if (idxRes >= 0 && idxRes < 300) legalneRuchy[idxRes] = temp1[m - f];
                                        e1++;
                                    }
                                    else {
                                        tem1 = false;
                                    }
                                }
                            }
                            m = z - 1;
                            for (int f = 0, p = 0; f < 7 && tem2 == true && counter2 < 3 && temp2[m - f] < 89 && temp2[m - f] > 10; f++, m++, p++) {
                                temp2[m - f] = temp2[m - f] - 9;
                                for (int o = 0; o < 64; o++) {
                                    if (pola[o].numerostateczny == temp2[m - f]) {
                                        ltem2[m - f] = o;
                                    }
                                }
                                if (ltem2[m - f] >= 0 && ltem2[m - f] < 64 && (pola[ktoryPion].pionek == 'B' && (pola[ltem2[m - f]].pionek == 'c' || pola[ltem2[m - f]].pionek == 'C')) && counter2 < 2) {
                                    counter2++;
                                    if (counter2 < 2) {
                                        int idx = 20 + f + m;
                                        if (idx >= 0 && idx < 300) ktoryZbity[idx] = ltem2[m - f];
                                    }
                                }
                                else if (ltem2[m - f] >= 0 && ltem2[m - f] < 64 && (pola[ktoryPion].pionek == 'C' && (pola[ltem2[m - f]].pionek == 'b' || pola[ltem2[m - f]].pionek == 'B')) && counter2 < 2) {
                                    counter2++;
                                    if (counter2 < 2) {
                                        int idx = 20 + f + m;
                                        if (idx >= 0 && idx < 300) ktoryZbity[idx] = ltem2[m - f];
                                    }
                                }
                                if (counter2 == 1 && ltem2[m - f] >= 0 && ltem2[m - f] < 64 && pola[ltem2[m - f]].wolne == true) {
                                    if (temp2[m - f] < 89 && temp2[m - f] > 10 && (temp2[m - f] % 10) < 9 && (temp2[m - f] % 10) > 0) {
                                        int idxRes = e2 + 128 + k;
                                        if (idxRes >= 0 && idxRes < 300) legalneRuchy[idxRes] = temp2[m - f];
                                        e2++;
                                    }
                                    else {
                                        tem2 = false;
                                    }
                                }
                            }
                            m = z - 1;
                            for (int f = 0, p = 0; f < 7 && tem3 == true && counter3 < 3 && temp3[m - f] < 89 && temp3[m - f] > 10; f++, m++, p++) {
                                temp3[m - f] = temp3[m - f] - 11;
                                for (int o = 0; o < 64; o++) {
                                    if (pola[o].numerostateczny == temp3[m - f]) {
                                        ltem3[m - f] = o;
                                    }
                                }
                                if (ltem3[m - f] >= 0 && ltem3[m - f] < 64 && (pola[ktoryPion].pionek == 'B' && (pola[ltem3[m - f]].pionek == 'c' || pola[ltem3[m - f]].pionek == 'C')) && counter3 < 2) {
                                    counter3++;
                                    if (counter3 < 2) {
                                        int idx = 36 + f + m;
                                        if (idx >= 0 && idx < 300) ktoryZbity[idx] = ltem3[m - f];
                                    }
                                }
                                else if (ltem3[m - f] >= 0 && ltem3[m - f] < 64 && (pola[ktoryPion].pionek == 'C' && (pola[ltem3[m - f]].pionek == 'b' || pola[ltem3[m - f]].pionek == 'B')) && counter3 < 2) {
                                    counter3++;
                                    if (counter3 < 2) {
                                        int idx = 36 + f + m;
                                        if (idx >= 0 && idx < 300) ktoryZbity[idx] = ltem3[m - f];
                                    }
                                }
                                if (counter3 == 1 && ltem3[m - f] >= 0 && ltem3[m - f] < 64 && pola[ltem3[m - f]].wolne == true) {
                                    if (temp3[m - f] < 89 && temp3[m - f] > 10 && (temp3[m - f] % 10) < 9 && (temp3[m - f] % 10) > 0) {
                                        int idxRes = e3 + 192 + k;
                                        if (idxRes >= 0 && idxRes < 300) legalneRuchy[idxRes] = temp3[m - f];
                                        e3++;
                                    }
                                    else {
                                        tem3 = false;
                                    }
                                }
                            }
                            m = z - 1;
                            for (int f = 0, p = 0; f < 7 && tem4 == true && counter4 < 3 && temp4[m - f] < 89 && temp4[m - f] > 10; f++, m++, p++) {
                                temp4[m - f] = temp4[m - f] + 9;
                                for (int o = 0; o < 64; o++) {
                                    if (pola[o].numerostateczny == temp4[m - f]) {
                                        ltem4[m - f] = o;
                                    }
                                }
                                if (ltem4[m - f] >= 0 && ltem4[m - f] < 64 && (pola[ktoryPion].pionek == 'B' && (pola[ltem4[m - f]].pionek == 'c' || pola[ltem4[m - f]].pionek == 'C')) && counter4 < 2) {
                                    counter4++;
                                    if (counter4 < 2) {
                                        int idx = 52 + f + m;
                                        if (idx >= 0 && idx < 300) ktoryZbity[idx] = ltem4[m - f];
                                    }
                                }
                                else if (ltem4[m - f] >= 0 && ltem4[m - f] < 64 && (pola[ktoryPion].pionek == 'C' && (pola[ltem4[m - f]].pionek == 'b' || pola[ltem4[m - f]].pionek == 'B')) && counter4 < 2) {
                                    counter4++;
                                    if (counter4 < 2) {
                                        int idx = 52 + f + m;
                                        if (idx >= 0 && idx < 300) ktoryZbity[idx] = ltem4[m - f];
                                    }
                                }
                                if (counter4 == 1 && ltem4[m - f] >= 0 && ltem4[m - f] < 64 && pola[ltem4[m - f]].wolne == true) {
                                    if (temp4[m - f] < 89 && temp4[m - f] > 10 && (temp4[m - f] % 10) < 9 && (temp4[m - f] % 10) > 0) {
                                        int idxRes = e4 + 256 + k;
                                        if (idxRes >= 0 && idxRes < 300) legalneRuchy[idxRes] = temp4[m - f];
                                        e4++;
                                    }
                                    else {
                                        tem4 = false;
                                    }
                                }
                            }
                            k = k + 14;
                        }
                    }
                }
            }

            //TUTAJ MASZ DO PRZEPATRZENIA TYCH DWOCH GLOWNYCH ZBIOROW
            //for (int o = 0; o < 300; o++) {
            //    cout << legalneRuchy[o] << endl;
            //}
            //cout << "" << endl;
            //for (int o = 0; o < 300; o++) {
            //    if (ktoryZbity[o] >= 0 && ktoryZbity[o] < 64) cout << ktoryZbity[o] << endl;
            //    else cout << -1 << endl;
            //}
            //std::this_thread::sleep_for(std::chrono::seconds(10));

            bool prawdapl = false, prawdagd = false, prawdaW = false, prawdaMO = false;
            for (int z = sprawdzany; z < ilosc; z++) {
                if (ruszekpl[z] == 'A' || ruszekpl[z] == 'B' || ruszekpl[z] == 'C' || ruszekpl[z] == 'D' || ruszekpl[z] == 'E' || ruszekpl[z] == 'F' || ruszekpl[z] == 'G' || ruszekpl[z] == 'H') {
                    prawdapl = true;
                }
                if (ruchgd[z] <= 8 && ruchgd[z] >= 1) {
                    prawdagd = true;
                }
                if (ktoryRuch[z] >= 0 && ktoryRuch[z] < 64 && pola[ktoryRuch[z]].wolne == true) {
                    prawdaW = true;
                }
                for (int j = 0; j < 300; j++) {
                    if (ktoryRuch[z] >= 0 && ktoryRuch[z] < 64 && pola[ktoryRuch[z]].numerostateczny == legalneRuchy[j]) {
                        prawdaMO = true;
                        break;
                    }
                }
                if ((prawdagd == false || prawdapl == false || prawdaW == false || prawdaMO == false) && i < 3) {
                    szachownica(pola);
                    cout << endl;
                    cout << "Wybrano zly ruch. Prosze ponownie wpisac " << z + 1 << " ruch: ";
                    cin >> ruszekpl[z] >> ruchgd[z];
                    system("cls");
                    sprawdzany = z;
                    break;
                }
                else if ((prawdapl == false || prawdagd == false || prawdaW == false || prawdaMO == false) && i == 3) {
                    cout << "Przekroczono 3 proby. Zamykanie." << endl;
                    std::this_thread::sleep_for(std::chrono::seconds(3));
                    exit(0);
                }
                else {
                    if (z + 1 == ilosc) {
                        break;
                    }
                }
                prawdapl = false, prawdagd = false, prawdaW = false, prawdaMO = false;
            }
            if (prawdapl == true && prawdagd == true && prawdaW == true && prawdaMO == true) {
                break;
            }
        }
        //std::this_thread::sleep_for(std::chrono::seconds(5));
        if (ilosc == 1 && (pola[ktoryPion].pionek == 'b' || pola[ktoryPion].pionek == 'c')) {
            pola[ktoryRuch[0]].pionek = pola[ktoryPion].pionek;
            pola[ktoryRuch[0]].wolne = pola[ktoryPion].wolne;
            if (ktoryRuch[0] >= 0 && ktoryRuch[0] < 64) pola[ktoryRuch[0]].czyWolne(pola[ktoryRuch[0]].wolne);
            pola[ktoryPion].wolne = true;
            pola[ktoryPion].czyWolne(pola[ktoryPion].wolne);
            for (int e = 0; e < 300; e++) {
                if (ktoryZbity[e] >= 0 && ktoryZbity[e] < 64) {
                    pola[ktoryZbity[e]].wolne = true;
                    pola[ktoryZbity[e]].czyWolne(pola[ktoryZbity[e]].wolne);
                }
            }
        }
        else if (ilosc > 1 && (pola[ktoryPion].pionek == 'b' || pola[ktoryPion].pionek == 'c')) {

            if (ktoryRuch[ilosc - 1] >= 0 && ktoryRuch[ilosc - 1] < 64) {
                pola[ktoryRuch[ilosc - 1]].pionek = pola[ktoryPion].pionek;
                pola[ktoryRuch[ilosc - 1]].wolne = pola[ktoryPion].wolne;
                pola[ktoryRuch[ilosc - 1]].czyWolne(pola[ktoryRuch[ilosc - 1]].wolne);
            }
            pola[ktoryPion].wolne = true;
            pola[ktoryPion].czyWolne(pola[ktoryPion].wolne);

            for (int e = 0; e < 300; e++) {
                if (ktoryZbity[e] >= 0 && ktoryZbity[e] < 64) {
                    pola[ktoryZbity[e]].wolne = true;
                    pola[ktoryZbity[e]].czyWolne(pola[ktoryZbity[e]].wolne);
                }
            }
        }
        else if (ilosc == 1 && (pola[ktoryPion].pionek == 'B' || pola[ktoryPion].pionek == 'C')) {
            pola[ktoryRuch[0]].pionek = pola[ktoryPion].pionek;
            pola[ktoryRuch[0]].wolne = pola[ktoryPion].wolne;
            if (ktoryRuch[0] >= 0 && ktoryRuch[0] < 64) pola[ktoryRuch[0]].czyWolne(pola[ktoryRuch[0]].wolne);
            pola[ktoryPion].wolne = true;
            pola[ktoryPion].czyWolne(pola[ktoryPion].wolne);
            for (int e = 0; e < 300; e++) {
                if (ktoryZbity[e] >= 0 && ktoryZbity[e] < 64) {
                    pola[ktoryZbity[e]].wolne = true;
                    pola[ktoryZbity[e]].czyWolne(pola[ktoryZbity[e]].wolne);
                }
            }
        }
        else {
            if (ktoryRuch[ilosc - 1] >= 0 && ktoryRuch[ilosc - 1] < 64) {
                pola[ktoryRuch[ilosc - 1]].pionek = pola[ktoryPion].pionek;
                pola[ktoryRuch[ilosc - 1]].wolne = pola[ktoryPion].wolne;
                pola[ktoryRuch[ilosc - 1]].czyWolne(pola[ktoryRuch[ilosc - 1]].wolne);
            }
            pola[ktoryPion].wolne = true;
            pola[ktoryPion].czyWolne(pola[ktoryPion].wolne);

            for (int e = 0; e < 300; e++) {
                if (ktoryZbity[e] >= 0 && ktoryZbity[e] < 64) {
                    pola[ktoryZbity[e]].wolne = true;
                    pola[ktoryZbity[e]].czyWolne(pola[ktoryZbity[e]].wolne);
                }
            }
        }
        //dodać królwoanie powyżej

        // reset ktoryZbity and legalneRuchy safely (removed copying from uninitialized arrays)
        for (int e = 0; e < 300; e++) ktoryZbity[e] = -1;
        for (int e = 0; e < 300; e++) legalneRuchy[e] = -1;

        system("cls");
        kolejnosc++;
        powtorka = true;
        for (int z = 0; z < ilosc; z++) {
            if (kolej == "bialego") {
                if (pola[ktoryRuch[z]].numergd == 8 && pola[ktoryRuch[z]].pionek == 'b') {
                    pola[ktoryRuch[z]].pionek = 'B';
                }
            }
            else if (kolej == "czarnego") {
                if (pola[ktoryRuch[z]].numergd == 1 && pola[ktoryRuch[z]].pionek == 'c') {
                    pola[ktoryRuch[z]].pionek = 'C';
                }
            }
        }

    } while (koniec(pola, wygrana) == false);
    cout << "Koniec gry, wygral " << wygrana << endl;
    szachownica(pola);
}


void szachownica(pole pola2[64]) {
    cout << "  A B C D E F G H  " << endl;
    cout << "8";
    for (int i = 56; i < 64; i++) {
        pola2[i].czyWolne(pola2[i].wolne);
        cout << " " << pola2[i].kolor;
    }
    cout << " 8" << endl;
    cout << "7";
    for (int i = 48; i < 56; i++) {
        pola2[i].czyWolne(pola2[i].wolne);
        cout << " " << pola2[i].kolor;
    }
    cout << " 7" << endl;
    cout << "6";
    for (int i = 40; i < 48; i++) {
        pola2[i].czyWolne(pola2[i].wolne);
        cout << " " << pola2[i].kolor;
    }
    cout << " 6" << endl;
    cout << "5";
    for (int i = 32; i < 40; i++) {
        pola2[i].czyWolne(pola2[i].wolne);
        cout << " " << pola2[i].kolor;
    }
    cout << " 5" << endl;
    cout << "4";
    for (int i = 24; i < 32; i++) {
        pola2[i].czyWolne(pola2[i].wolne);
        cout << " " << pola2[i].kolor;
    }
    cout << " 4" << endl;
    cout << "3";
    for (int i = 16; i < 24; i++) {
        pola2[i].czyWolne(pola2[i].wolne);
        cout << " " << pola2[i].kolor;
    }
    cout << " 3" << endl;
    cout << "2";
    for (int i = 8; i < 16; i++) {
        pola2[i].czyWolne(pola2[i].wolne);
        cout << " " << pola2[i].kolor;

    }
    cout << " 2" << endl;
    cout << "1";
    for (int i = 0; i < 8; i++) {
        pola2[i].czyWolne(pola2[i].wolne);
        cout << " " << pola2[i].kolor;
    }
    cout << " 8" << endl;
    cout << "  A B C D E F G H  " << endl;
}
bool koniec(pole pola3[64], string& wygrany) {
    int obyC = 0, obyB = 0;
    for (int i = 0; i < 64; i++) {
        if (pola3[i].kolor == 'b') {
            obyB++;
        }
        if (pola3[i].kolor == 'B') {
            obyB++;
        }
        if (pola3[i].kolor == 'c') {
            obyC++;
        }
        if (pola3[i].kolor == 'C') {
            obyC++;
        }
    }
    if (obyC == 0) {
        wygrany = "bialy.";
        return true;
    }
    if (obyB == 0) {
        wygrany = "czarny.";
        return true;
    }
    else {
        return false;
    }
}
