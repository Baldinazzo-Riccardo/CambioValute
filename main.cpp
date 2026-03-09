#include <iostream>
#include <fstream>
#include <ctime>
#include <thread>
#include <time.h>

#define DOLLAR_VALUE 1,1561
#define POUND_VALUE 1,15
#define EURO_VALUE 1


using namespace std;

ofstream File("File.csv");

typedef enum {
    EURO,
    DOLLAR,
    POUND
}CurrentType;

typedef struct {
    float Time;
    float ValueInEuro;
    float ValueInDollar;
    float ValueInPound;
    CurrentType Type;
} MONEY;


//trhead produttori
float EuroSterlina(float euro) {
    return euro*(float)POUND_VALUE;
}


float SterlinaDollaro(float pounds) {
    return pounds*(float)DOLLAR_VALUE;
}


float EuroDollaro(float euro) {
    return euro*(float)POUND_VALUE;
}

void WriteOnFile(string message) {
    File << message << endl;
}


MONEY SetValues() {
    MONEY money;
    money.Time = 0;

    int num;

    cout << "Scegli il formato iniziale del tuo denaro:" << endl;
    cout << "Inserisci numero (1-EURO, 2-DOLLARI, 3-STERLINE)" << endl;

    cin >> num;

    switch (num) {
        case 1:
            money.Type = EURO;
            break;
        case 2:
            money.Type = DOLLAR;
            break;
        case 3:
            money.Type = POUND;
            break;
        default:
            money.Type = EURO;
            break;
    }

    cout << "Inserisci il prezzo in euro" << endl;
    cin >> money.ValueInEuro;

    thread converter_europound(EuroSterlina, money.ValueInEuro);

    converter_europound.join();
        
    thread converter_eurodollar(EuroDollaro, money.ValueInEuro);

    thread converter_pounddollar(SterlinaDollaro, money.ValueInPound);


    return money;
}




int main() {
    cout << "               - INIZIO CODICE CAMBIO VALUTE: -" << endl;

    MONEY m1;
    MONEY m2;




    string msg = "messaggio di prova";

    thread writer(WriteOnFile, msg);


    File.close();
    return 0;
}