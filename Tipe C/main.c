#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <time.h>

typedef char string[100];

typedef struct
{
	string namaPrestasi;
	int jumlahPrestasi;
}Prestasi_12519;

typedef struct
{
	string nama;
	int umur;
	int dd, mm, yyyy;
	int nomor;
	Prestasi_12519 pres;
}Pemain_12519;

// TUGAS
typedef struct 
{
    string name;
    int hp;
    int att_min;
    int att_max;
}Pokemon;

//UGD
void showMenu();
void menuReset();
void menuUbah();
void initData(Pemain_12519 *P);
bool cekEmpty(Pemain_12519 P1, Pemain_12519 P2);
bool cekFull(Pemain_12519 P1, Pemain_12519 P2);
void tampilData(Pemain_12519 P);
void hapusData(Pemain_12519 *P);
void inputData(Pemain_12519 *P, string nama, int umur, int dd, int mm, int yyyy, int nomor, string prestasi, int jumlah);
//BONUS
void ubahPrestasi(Pemain_12519 *P, string prestasi);
//TUGAS
void initPokemon(Pokemon *p, string name, int hp, int min, int max);
void printBattleStatus(Pokemon p1, Pokemon p2);
int generateAttack(int min, int max);
void showAttack(Pokemon p);

int main(int argc, char *argv[]) {
	string user, pass;
	char menu, submenu, submenu2;
	Pemain_12519 P1, P2, temp;
	string nama, prestasi;
	int jumlah, nomor, umur;
	int dd, mm, yyyy;
	srand(time(NULL));
	
	Pokemon p1, p2;
	int battle_turn, act, att;
	int random;
	
	initData(&P1);
	initData(&P2);
	
	while(1){
		system("cls");
		printf("\t=== LOGIN [EA SPORTS] ===\n");
		printf("\nMasukkan Username       : ");fflush(stdin);gets(user);
		printf("\nMasukkan Password       : ");fflush(stdin);gets(pass);
		if(strcmp(user,"admin")==0 && strcmp(pass,"admin")==0){
			printf("\n\tHallo %s, Anda Berhasil Login!!!", user);
			break;
		}else{
			printf("\n\tUsername atau Password Anda Salah!");
		}getch();
	}
	getch();
	system("cls");
	printf("\n\n\n\t\t\t\t");
	int i;
	for(i = 0; i < 10; i ++){	
		printf("====");
		Sleep(100);
	}
	sleep(1);
	do{
		system("cls");
		showMenu();menu = getche(); getch();
		switch(menu)
		{
			case '1':
				if(cekFull(P1,P2) == true){
					printf("\n\t[!] Anda Sudah Menginputkan Semua Data [!]");
				}else{
					printf("\n\t\t--- Input Data Pemain ---\n");
					while(1){
						printf("\n\tMasukkan Nama Pemain\t: ");fflush(stdin);gets(nama);
						if(strcmp(nama,"-")==0 || strlen(nama)==0){
							printf("\n\t[!] Inputan Tidak Boleh Kosong atau '-' [!]\n");
						}else{
							break;
						}
					}
					
					while(1){
						printf("\n\tMasukkan Umur Pemain\t: ");scanf("%d", &umur);
						if(umur<=0){
							printf("\n\t[!] Inputan Harus Tidak Boleh Kurang dari atau Sama Dengan '0' [!]\n");
						}else{
							break;
						}
					}
					
					while(1){
						printf("\n\tMasukkan Tanggal Lahir Pemain (dd-mm-yyyy)\t: ");scanf("%d-%d-%d", &dd, &mm, &yyyy);
						if(dd <= 0 || mm <= 0 || yyyy <= 0){
							printf("\n\t[!] Format Inputan Salah [!]\n");
						}else{
							break;
						}
					}
				
					nomor = rand()%(99-1+1)+1;
					
					printf("\n\t\t--- Input Prestasi Pemain ---\n");
					
					while(1){
						printf("\n\tMasukkan Nama Prestasi Pemain (UCL | Piala Dunia | Ballon d'Or)\t: ");fflush(stdin);gets(prestasi);
						if(strcmp(prestasi,"UCL") !=0 && strcmp(prestasi,"Piala Dunia") && strcmp(prestasi,"Ballon d'Or")){
							printf("\n\t[!] Inputan Salah [!]\n");
						}else{
							break;
						}
					}
					
					while(1){
						printf("\n\tMasukkan Jumlah Penghargaan\t: ");scanf("%d", &jumlah);
						if(jumlah<=0){
							printf("\n\t[!] Inputan Harus Tidak Boleh Kurang dari atau Sama Dengan '0' [!]\n");
						}else{
							break;
						}
					}
					
					if(P1.pres.jumlahPrestasi == 0)
					{
						inputData(&P1, nama, umur, dd, mm, yyyy, nomor, prestasi, jumlah);
					}
					else
					{
						inputData(&P2, nama, umur, dd, mm, yyyy, nomor, prestasi, jumlah);			
					}	
					printf("\n\t[!] Berhasil Menginputkan Data [!]");	
				}	
			break;
			
			case '2':
				if(cekEmpty(P1, P2) == true)
				{
					printf("\n\t[!] Anda Belum Menginputkan Data [!]");
				}
				else
				{
					printf("\n\t--- Tampil Data Pemain ---\n");
					if(P1.pres.jumlahPrestasi != 0)
						tampilData(P1);
						
					if(P2.pres.jumlahPrestasi != 0)
						tampilData(P2);
				}
			break;
			
			case '3':
				if(cekEmpty(P1, P2) == true)
				{
					printf("\n\t[!] Anda Belum Menginputkan Data [!]");
				}
				else
				{
					do{
						system("cls");
						menuReset(); submenu = getche(); getch();
						switch(submenu){
							case '1' :
								initData(&P1);
								initData(&P2);
								printf("\n\t[-] Berhasil Mereset Semua Data [-]");
							break;
							
							case '2' :
								printf("\n\tMasukkan Nama Pemain\t: ");fflush(stdin);gets(nama);
								if(strcmp(nama,P1.nama)==0){
									hapusData(&P1);
									printf("\n\t[-] Berhasil Mereset Data Pemain Pertama[-]\n");
								}else if(strcmp(nama,P2.nama)==0){
									hapusData(&P2);
									printf("\n\t[-] Berhasil Mereset Data Pemain Kedua[-]\n");
								}else{
									printf("\n\t[!] Nama Pemain Tidak Ada [!]");
								}
							break;
							
							case 27:
								printf("\n\n\t~Back To Main Menu... [!]");
							break;
							
							default:
								printf("\n[!] Menu Tidak Ada [!]");
							break;
						}getch();
					}while(submenu != 27);	
				}
			break;
			
			case '4':
				if(cekEmpty(P1, P2) == true)
				{
					printf("\n\t[!] Anda Belum Menginputkan Data [!]");
				}
				else
				{
					printf("\n\t--- [Ubah Prestasi Pemain] ---");
					printf("\n\tMasukkan Nama Pemain\t: ");fflush(stdin);gets(nama);	
					if(strcmp(nama,P1.nama)==0) temp = P1;
					else if(strcmp(nama, P2.nama)==0) temp = P2;
					else
					{
						printf("\n\t[!] Nama Pemain Tidak Ada [!]");
						break;
					}
					do{
						system("cls");
						menuUbah(); submenu2 = getche(); getch();
						switch(submenu2){
							case '1' :
								ubahPrestasi(&temp, "UCL");
			                    if(strcmp(nama, P1.nama) == 0) P1 = temp;
			                    else P2 = temp;
							break;
							
							case '2' :
								ubahPrestasi(&temp, "Piala Dunia");
			                    if(strcmp(nama, P1.nama) == 0) P1 = temp;
			                    else P2 = temp;
							break;
							
							case '3' :
								ubahPrestasi(&temp, "Ballon d'Or");
			                    if(strcmp(nama, P1.nama) == 0) P1 = temp;
			                    else P2 = temp;
							break;
						
							case 27:
								printf("\n\n\t~Back To Main Menu... [!]");
							break;
							
							default:
								printf("\n[!] Menu Tidak Ada [!]");
							break;
						}getch();
					}while(submenu2 != 27);	
				}
			break;
			
			case '5':
				battle_turn = 1;
				initPokemon(&p1, "Mudkip", 1000, 70, 100);
				initPokemon(&p2, "Torchic", 1200, 40, 120);
				do{
					printBattleStatus(p1,p2);
					switch(battle_turn)
					{
						case 1:
							showAttack(p1); scanf("%d", &act);
							if(act == 1)
							{
								random = rand() % 2 + 1;
				                att = generateAttack(p1.att_min, p1.att_max);
				                if(random == 2) 
								{
				                    att *= 2;
				                    printf("\n\t[*] CRITICAL HIT !");
				                }
				                printf("\n\t[*] %d Damage has been done!", att);
			                	p2.hp -= att;
							}
							else if(act == 2)
							{
								printf("\n\t[*] %s surrendered, %s won with %d HP left", p1.name, p2.name, p2.hp); 
							}
							else continue;
							battle_turn ++;
						break;
						
						case 2:
							showAttack(p2); scanf("%d", &act);
							if(act == 1)
							{
								random = rand() % 2 + 1;
				                att = generateAttack(p2.att_min, p2.att_max);
				                if(random == 2) 
								{
				                    att *= 2;
				                    printf("\n\t[*] CRITICAL HIT !");
				                }
				                printf("\n\t[*] %d Damage has been done!", att);
			                	p1.hp -= att;
							}
							else if(act == 2)
							{
								printf("\n\t[*] %s surrendered, %s won with %d HP left", p2.name, p1.name, p1.hp); 
							}
							else continue;
							battle_turn --;
						break;
					}getch();
				}while(p1.hp > 0 && p2.hp > 0 && act !=2);
				
				if(p1.hp <= 0) 
				{
			        printBattleStatus(p1, p2);
			        printf("\n\t[!] %s fainted [!]", p1.name);
			        printf("\n\t[*] %s won with %d HP left", p2.name, p2.hp);
			    } 
				else if(p2.hp <= 0) 
				{
			        printBattleStatus(p1, p2);
			        printf("\n\t[!] %s fainted [!]", p2.name);
			        printf("\n\t[*] %s won with %d HP left", p1.name, p1.hp);
			    }
			break;
			
			case 27:
				printf("\n~\tNAMA | NPM | KELAS");
			break;
			
			default:
				printf("\n[!] Menu Tidak Ada [!]");
			break;
		}getch();
	}while(menu != 27);

	return 0;
}

void showMenu()
{
	printf("\n=== [UGD RECORD (FIFA)] ===\n");
	printf("\n1. Masukkan Data Pemain");
	printf("\n2. Show Data Pemain");
	printf("\n3. Reset Data Pemain");
	printf("\n\n=== [BONUS] ===\n");
	printf("\n4. Ubah Data Pemain");
	printf("\n\n=== [TUGAS POKEMON] ===\n");
	printf("\n5. Enter Battle");
	printf("\n\n[ESC] Keluar Program");
	printf("\n>>> ");
}

void menuReset()
{
	printf("\n        --- [Reset Data Pemain] ---\n");
	printf("\n1. Reset Semua Data Pemain");
	printf("\n2. Reset Salah Satu Data Pemain");
	printf("\n[ESC] Keluar Menu Reset Data Pemain");
	printf("\n>>> ");
}

void menuUbah()
{
	printf("\n        --- [Ubah Prestasi Pemain] ---");
	printf("\n1. UCL");
	printf("\n2. Piala Dunia");
	printf("\n3. Ballon d'Or");
	printf("\n[ESC] Keluar Menu Update Prestasi Pemain");
	printf("\n>>> ");
}

void initData(Pemain_12519 *P)
{
	strcpy(P->nama, "-");
	P->umur = 0;
	P->dd = 0;
	P->mm = 0;
	P->yyyy = 0;
	P->nomor = 0;
	strcpy(P->pres.namaPrestasi, "-");
	P->pres.jumlahPrestasi = 0;
}

bool cekEmpty(Pemain_12519 P1, Pemain_12519 P2)
{
	return (strcmp(P1.nama, "-") == 0 && strcmp(P2.nama, "-") == 0);
}

bool cekFull(Pemain_12519 P1, Pemain_12519 P2)
{
	return (strcmp(P1.nama, "-") != 0 && strcmp(P2.nama, "-") != 0);
}

void tampilData(Pemain_12519 P)
{
	printf("\n\t\t[*] Data Pemain");
	printf("\n\t\t\tNama Pemain\t\t: %s", P.nama);
	printf("\n\t\t\tUmur Pemain\t\t: %d", P.umur);
	printf("\n\t\t\tTanggal Lahir Pemain\t: %02d-%02d-%04d", P.dd, P.mm, P.yyyy);
	printf("\n\t\t\tNomor Punggung\t\t: %d", P.nomor);
	printf("\n\n\t\t\t--- Tampil Prestasi Pemain ---\n");
	printf("\n\t\t\t\tNama Prestasi\t: %s", P.pres.namaPrestasi);
	printf("\n\t\t\t\tJumlah Prestasi\t: %d", P.pres.jumlahPrestasi);
}

void hapusData(Pemain_12519 *P){
	inputData(&(*P), "-", 0, 0, 0, 0, 0, "-", 0);
}

void inputData(Pemain_12519 *P, string nama, int umur, int dd, int mm, int yyyy, int nomor, string prestasi, int jumlah)
{
	strcpy(P->nama, nama);
	P->umur = umur;
	P->dd = dd;
	P->mm = mm;
	P->yyyy = yyyy;
	P->nomor = nomor;
	strcpy(P->pres.namaPrestasi, prestasi);
	P->pres.jumlahPrestasi = jumlah;
}

//BONUS
void ubahPrestasi(Pemain_12519 *P, string prestasi)
{
	if(strcmp(P->pres.namaPrestasi, prestasi) == 0)
	{
		printf("\n\t[!] Tidak Bisa Mengubah Ke Prestasi Ini [!]\n");
		return;
	}
	while(1)
	{
		printf("\n\tMasukkan Jumlah Penghargaan: "); scanf("%d", &P->pres.jumlahPrestasi);
		if(P->pres.jumlahPrestasi <= 0)
		{
			printf("\n\t[!] Inputan Harus Tidak Boleh Kurang dari atau Sama Dengan '0' [!]\n");
		}
		else
		{
			strcpy(P->pres.namaPrestasi, prestasi);
			printf("\n\t[!] Berhasil Mengubah Prestasi & Jumlah Penghargaan [!]\n");
			break;
		}
	}
}


//TUGAS
void initPokemon(Pokemon *p, string name, int hp, int min, int max)
{
	strcpy(p->name, name);
	p->hp = hp;
	p->att_min = min;
	p->att_max = max;
}

void printBattleStatus(Pokemon p1, Pokemon p2) 
{
    system("cls");
    printf("\n\t---------- POKEMON BATTLE ---------");
    printf("\n\n\t-----------             ------------");
    printf("\n\t|%s|        vs       |%s|", p1.name, p2.name);
    printf("\n\t-----------             ------------");
    if(p1.hp < 0) p1.hp = 0;
	if(p2.hp < 0) p2.hp = 0;
    printf("\n\tHP  : %d\t\tHP  : %d", p1.hp, p2.hp);
    printf("\n\tAtt : %d-%d\t\tAtt : %d-%d\n\n", p1.att_min, p1.att_max, p2.att_min, p2.att_max);
}

int generateAttack(int min, int max) 
{
    return rand() % (max - min + 1) + min;
}

void showAttack(Pokemon p)
{
	printf("\t%s's Turn !", p.name); 
	printf("\n\t[1] Normal Attack"); 
	printf("\n\t[2] Surrender"); 
	printf("\n\t>>> ");
}
