#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <time.h>

typedef char string[100];

typedef struct
{
	string namaTim;
	int tahun;
}Tim_12519;

typedef struct
{
	string namaDriver;
	int horsePower;
	int dd, mm, yyyy;
	int topSpeed;
	Tim_12519 tim;
}Mobil_12519;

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
void initData(Mobil_12519 *M);
bool cekEmpty(Mobil_12519 M1, Mobil_12519 M2);
bool cekFull(Mobil_12519 M1, Mobil_12519 M2);
void tampilData(Mobil_12519 M);
void hapusData(Mobil_12519 *M);
void inputData(Mobil_12519 *M, string nama, int horsePower, int dd, int mm, int yyyy, int topSpeed, string namaTim, int tahun);
//BONUS
void ubahTim(Mobil_12519 *M, string tim);
//TUGAS
void initPokemon(Pokemon *p, string name, int hp, int min, int max);
void printBattleStatus(Pokemon p1, Pokemon p2);
int generateAttack(int min, int max);
void showAttack(Pokemon p);

int main(int argc, char *argv[]) {
	string user, pass;
	char menu, submenu, submenu2;
	Mobil_12519 M1, M2, temp;
	string nama, namaTim;
	int tahun, topSpeed, horsePower;
	int dd, mm, yyyy;
	srand(time(NULL));
	
	Pokemon p1, p2;
	int battle_turn, act, att;
	int random;
	
	initData(&M1);
	initData(&M2);
	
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
		showMenu();menu = getche();getch(); 
		switch(menu)
		{
			case '1':
				if(cekFull(M1,M2) == true){
					printf("\n\t[!] Anda Sudah Menginputkan Semua Data [!]");
				}else{
					printf("\n\t\t--- Input Data Mobil ---\n");
					while(1){
						printf("\n\tMasukkan Nama Driver\t: ");fflush(stdin);gets(nama);
						if(strcmp(nama,"-")==0 || strlen(nama)==0){
							printf("\n\t[!] Inputan Tidak Boleh Kosong atau '-' [!]\n");
						}else{
							break;
						}
					}
					
					while(1){
						printf("\n\tMasukkan Horse Power\t: ");scanf("%d", &horsePower);
						if(horsePower<=0){
							printf("\n\t[!] Inputan Harus Tidak Boleh Kurang dari atau Sama Dengan '0' [!]\n");
						}else{
							break;
						}
					}
					
					while(1){
						printf("\n\tMasukkan Tanggal Keluaran Mobil (dd-mm-yyyy)\t: ");scanf("%d-%d-%d", &dd, &mm, &yyyy);
						if(dd <= 0 || mm <= 0 || yyyy <= 0){
							printf("\n\t[!] Format Inputan Salah [!]\n");
						}else{
							break;
						}
					}
				
					topSpeed = rand()%(370-320+1)+320;
					
					printf("\n\t\t--- Input Tim Mobil ---\n");
					
					while(1){
						printf("\n\tMasukkan Nama Tim Mobil (Oracle Red Bull Racing | McLaren F1 Team)\t: ");fflush(stdin);gets(namaTim);
						if(strcmp(namaTim,"Oracle Red Bull Racing") && strcmp(namaTim,"McLaren F1 Team")){
							printf("\n\t[!] Inputan Salah [!]\n");
						}else{
							break;
						}
					}
					
					while(1){
						printf("\n\tMasukkan Tahun Bergabung\t: ");scanf("%d", &tahun);
						if(tahun<=0){
							printf("\n\t[!] Inputan Harus Tidak Boleh Kurang dari atau Sama Dengan '0' [!]\n");
						}else{
							break;
						}
					}
					
					if(M1.tim.tahun == 0)
					{
						inputData(&M1, nama, horsePower, dd, mm, yyyy, topSpeed, namaTim, tahun);
					}
					else
					{
						inputData(&M2, nama, horsePower, dd, mm, yyyy, topSpeed, namaTim, tahun);	
					}	
					printf("\n\t[!] Berhasil Menginputkan Data [!]");	
				}	
			break;
			
			case '2':
				if(cekEmpty(M1, M2) == true)
				{
					printf("\n\t[!] Anda Belum Menginputkan Data [!]");
				}
				else
				{
					printf("\n\t--- Tampil Data Mobil ---\n");
					if(M1.tim.tahun != 0)
						tampilData(M1);
						
					if(M2.tim.tahun != 0)
						tampilData(M2);
				}
			break;
			
			case '3':
				if(cekEmpty(M1, M2) == true)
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
								initData(&M1);
								initData(&M2);
								printf("\n\t[-] Berhasil Mereset Semua Data [-]");
							break;
							
							case '2' :
								printf("\n\tMasukkan Nama Driver\t: ");fflush(stdin);gets(nama);
								if(strcmp(nama,M1.namaDriver)==0){
									hapusData(&M1);
									printf("\n\t[-] Berhasil Mereset Data Mobil Pertama[-]\n");
								}else if(strcmp(nama,M2.namaDriver)==0){
									hapusData(&M2);
									printf("\n\t[-] Berhasil Mereset Data Mobil Kedua[-]\n");
								}else{
									printf("\n\t[!] Nama Driver Tidak Ada [!]");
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
				if(cekEmpty(M1, M2) == true)
				{
					printf("\n\t[!] Anda Belum Menginputkan Data [!]");
				}
				else
				{
					printf("\n\t--- [Ubah Tim Mobil] ---");
					printf("\n\tMasukkan Nama Driver\t: ");fflush(stdin);gets(nama);	
					if(strcmp(nama,M1.namaDriver)==0) temp = M1;
					else if(strcmp(nama, M2.namaDriver)==0) temp = M2;
					else
					{
						printf("\n\t[!] Nama Driver Tidak Ada [!]");
						break;
					}
					do{
						system("cls");
						menuUbah(); submenu2 = getche(); getch();
						switch(submenu2){
							case '1' :
								ubahTim(&temp, "Oracle Red Bull Racing");
			                    if(strcmp(nama, M1.namaDriver) == 0) M1 = temp;
			                    else M2 = temp;
							break;
							
							case '2' :
								ubahTim(&temp, "McLaren F1 Team");
			                    if(strcmp(nama, M1.namaDriver) == 0) M1 = temp;
			                    else M2 = temp;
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
				initPokemon(&p1, "Treecko", 1200, 75, 100);
				initPokemon(&p2, "Totodile", 1200, 50, 110);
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
	printf("\n=== [UGD RECORD (FORMULA ONE)] ===\n");
	printf("\n1. Masukkan Data Mobil");
	printf("\n2. Show Data Mobil");
	printf("\n3. Reset Data Mobil");
	printf("\n\n=== [BONUS] ===\n");
	printf("\n4. Ubah Data Mobil");
	printf("\n\n=== [TUGAS POKEMON] ===\n");
	printf("\n5. Enter Battle");
	printf("\n\n[ESC] Keluar Program");
	printf("\n>>> ");
}

void menuReset()
{
	printf("\n        --- [Reset Data Mobil] ---\n");
	printf("\n1. Reset Semua Data Mobil");
	printf("\n2. Reset Salah Satu Data Mobil");
	printf("\n[ESC] Keluar Menu Reset Data Mobil");
	printf("\n>>> ");
}

void menuUbah()
{
	printf("\n        --- [Ubah Tim Mobil] ---");
	printf("\n1. Oracle Red Bull Racing");
	printf("\n2. McLaren F1 Team");
	printf("\n[ESC] Keluar Menu Update Tim Mobil");
	printf("\n>>> ");
}

void initData(Mobil_12519 *M)
{
	strcpy(M->namaDriver, "-");
	M->horsePower = 0;
	M->dd = 0;
	M->mm = 0;
	M->yyyy = 0;
	M->topSpeed = 0;
	strcpy(M->tim.namaTim, "-");
	M->tim.tahun = 0;
}

bool cekEmpty(Mobil_12519 M1, Mobil_12519 M2)
{
	return (strcmp(M1.namaDriver, "-") == 0 && strcmp(M2.namaDriver, "-") == 0);
}

bool cekFull(Mobil_12519 M1, Mobil_12519 M2)
{
	return (strcmp(M1.namaDriver, "-") != 0 && strcmp(M2.namaDriver, "-") != 0);
}

void tampilData(Mobil_12519 M)
{
	printf("\n\t\t[*] Data Mobil");
	printf("\n\t\t\tNama Driver\t: %s", M.namaDriver);
	printf("\n\t\t\tHorse Power\t: %d", M.horsePower);
	printf("\n\t\t\tTanggal Keluaran: %02d-%02d-%04d", M.dd, M.mm, M.yyyy);
	printf("\n\t\t\tTop Speed\t: %d km/h", M.topSpeed);
	printf("\n\n\t\t\t--- Tampil Tim Mobil ---\n");
	printf("\n\t\t\t\tNama Tim\t: %s", M.tim.namaTim);
	printf("\n\t\t\t\tTahun Bergabung\t: %d", M.tim.tahun);
}

void hapusData(Mobil_12519 *M){
	inputData(&(*M), "-", 0, 0, 0, 0, 0, "-", 0);
}

void inputData(Mobil_12519 *M, string nama, int horsePower, int dd, int mm, int yyyy, int topSpeed, string namaTim, int tahun)
{
	strcpy(M->namaDriver, nama);
	M->horsePower = horsePower;
	M->dd = dd;
	M->mm = mm;
	M->yyyy = yyyy;
	M->topSpeed = topSpeed;
	strcpy(M->tim.namaTim, namaTim);
	M->tim.tahun = tahun;
}

//BONUS
void ubahTim(Mobil_12519 *M, string tim)
{
	if(strcmp(M->tim.namaTim, tim) == 0)
	{
		printf("\n\t[!] Tidak Bisa Mengubah Ke Tim Ini [!]\n");
		return;
	}
	while(1)
	{
		printf("\n\tMasukkan Tahun Terbentuknya Tim\t: ");scanf("%d", &M->tim.tahun);
		if(M->tim.tahun<=0){
			printf("\n\t[!] Inputan Harus Tidak Boleh Kurang dari atau Sama Dengan '0' [!]\n");
		}
		else
		{
			strcpy(M->tim.namaTim, tim);
			printf("\n\t[!] Berhasil Mengubah Tim & Tahun Terbentuknya [!]\n");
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
    printf("\n\t|%s|       vs      |%s|", p1.name, p2.name);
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
