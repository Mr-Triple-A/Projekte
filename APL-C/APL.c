#define _CRT_SECURE_NO_DEPRECATE
#include <stdio.h>
#include <string.h>

#define MAX_AKTIENZEILEN 100   // Maximale Anzahl der Spalten (angenommen 100)

struct aktiendaten {
	char isin[15];				// ISIN-Code eigentlich 12 Zeichen + '\0' = 13 Zeichen 
	char name[50];				// Name der Aktie habe ich auf max 50 Zeichen inkl. Nullzeichen gesetzt 
	int anzahl;					// Anzahl = Integer (ganzzahlige Werte)
	float kurs;					// Kurs = float (Gleitkommazahl)
	float dividende;			// Dividende = float (Gleitkommazahl)
	char datum[11];				// Datum im Format "DD-MM-YYYY"(10 Zeichen + '\0')
	char person[30];			// Name der Käufer bzw. Verkäufer habe ich auf 30 Zeichen inkl. Nullzeichen begrenzt
	double dividendenrendit;	// Dividendenrendite = double (Gleitkommazahl) , double, um präziser zu sein.
};



void bubbleSortNames(struct aktiendaten arr[], int aktiendaten_count) {
	for (int i = 0; i < aktiendaten_count - 1; i++) {
		for (int j = 0; j < aktiendaten_count - i - 1; j++) {
			if (strcmp(arr[j].name, arr[j + 1].name) > 0) {
				// Tausche die Namen, wenn sie in der falschen Reihenfolge sind
				struct aktiendaten temp = arr[j];
				arr[j] = arr[j + 1];
				arr[j + 1] = temp;
			}
		}
	}
}


void printAktiennamen(struct aktiendaten arr[], int aktiendaten_count) {
	printf("Sortierte Aktiennamen:\n");
	for (int i = 0; i < aktiendaten_count; i++)
	{
		if (i == 0 || strcmp(arr[i].name, arr[i - 1].name) != 0)	//  0 oder NULL
		{
			printf("%s\n", arr[i].name);
		}
	}
}

void dividendenrendite_Rechnen(struct aktiendaten arr[], int aktiendaten_count) // Dividendenrendite Rechnen
{

	for (int i = 0; i < aktiendaten_count; i++)
	{
		arr[i].dividendenrendit = (arr[i].dividende / arr[i].kurs) * 100;
		printf("Dividendenrendit: %.2lf\n", arr[i].dividendenrendit);
	}
}

void dkk_Rechnen(struct aktiendaten arr[], int aktiendaten_count)					// Durchschnittlichen Kurs aller getätigten Käufe
{
	float sum_der_Kurse = 0.0;

	for (int i = 0; i < aktiendaten_count; i++)
	{
		if (arr[i].anzahl > 0)				// guckt, ob der gekauft wurde und nicht verkauft
											// Frage = muss man wenn etwas (Anzahl) verkauft wurde minus rechnen oder durch 6 anstatt durch 8?
		{
			sum_der_Kurse = sum_der_Kurse + arr[i].kurs;

		}

	}
	//float abs_sum_der_Kurse = fabs(sum_der_Kurse);
	float dkk = sum_der_Kurse / aktiendaten_count;
	printf("Durchschnittlicher Kurs aller getätigten Käufe ist: %lf\n", dkk);
}

void transaktion(struct aktiendaten arr[], int aktiendaten_count)
{
	printf("Alle von Klaus getätigten Transaktionen\n");
	for (int i = 0; i < aktiendaten_count; i++)
	{
		if (strcmp(arr[i].person, "Klaus") == 0)
		{
			if (arr[i].anzahl > 0.0)
			{
				printf("Es wurde %d gekauft\n", arr[i].anzahl);
			}
			else if (arr[i].anzahl < 0.0)
			{
				printf("Es wurde %d verkauft\n", arr[i].anzahl);
			}
			else
			{
				printf("Es wurde weder gekauft, noch verkauft\n");
			}
		}
	}
}



int main() {
	struct aktiendaten daten[MAX_AKTIENZEILEN];
	int a = 0;
	//int m = sizeof(daten) / sizeof(daten[0]); // m = size of array //maximale Anzahl der zeilen braucht man nicht 
												 //da man mit aktiencount Anzahl der zeilen zählt 

	int aktiendaten_count = 0; // Anzahl der Zeilen 

	FILE* csv_file = fopen("C:\\Users\\nabiz\\Desktop\\Desktop\\Studium\\Programmierung 1\\APL\\stocks.txt", "r");
	if (csv_file == NULL) {
		perror("Fehler beim Öffnen der Datei");
		return 1;
	}

	while (fscanf(csv_file, "%[^;];%[^;];%d;%f;%f;%[^;];%[^\n]\n",
		daten[aktiendaten_count].isin,
		daten[aktiendaten_count].name,
		&daten[aktiendaten_count].anzahl,
		&daten[aktiendaten_count].kurs,
		&daten[aktiendaten_count].dividende,
		daten[aktiendaten_count].datum,
		daten[aktiendaten_count].person) == 7) {
		aktiendaten_count++;
		if (aktiendaten_count >= MAX_AKTIENZEILEN) {
			fprintf(stderr, "Maximale Anzahl von Aktiendaten erreicht.\n");
			break;
		}
	}

	fclose(csv_file);
	do
	{
		printf("Das ist das Menü\n");
		printf("1: Zeige die alphabetisch sortierte Aktiennamen\n");
		printf("2: Rechne die Dividendenrendite\n");
		printf("3: Rechne Durchschnittlichen Kurs aller getätigten Käufe\n");
		printf("4: Zeige die Transaktionen von Klaus\n");
		printf("5: Menü schließen\n");
		printf("Was soll gemacht werden. Wähle die zugehörige Zahl \n");
		scanf("%d", &a);
		if (a > 0 || a < 5)
		{
			switch (a)
			{
			case 1:
				bubbleSortNames(daten, aktiendaten_count);
				printAktiennamen(daten, aktiendaten_count);
				break;
			case 2:
				dividendenrendite_Rechnen(daten, aktiendaten_count);
				break;
			case 3:
				dkk_Rechnen(daten, aktiendaten_count);
				break;
			case 4:
				transaktion(daten, aktiendaten_count);
				break;
			default:
				printf("Das Menü wurde geschlossen\n");
				break;
			}
		}
		else
		{
			printf("Du solltest eine Zahl zwischen 1 und 5 wählen!!!\n");
		}
	} while (a > 0 || a < 5);


	return 0;
}