#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <time.h>

typedef char string[100];

typedef struct
{
	string tipe;
	int jumlah;
}Skin_12519;

typedef struct
{
	string nama;
	string gender;
	string role;
	int nomor;
	Skin_12519 skin;
}Agent_12519;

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
void initData(Agent_12519 *A);
bool cekEmpty(Agent_12519 A1, Agent_12519 A2);
bool cekFull(Agent_12519 A1, Agent_12519 A2);
void tampilData(Agent_12519 A);
void hapusData(Agent_12519 *A);
void inputData(Agent_12519 *A, string nama, string gender, string role, int nomor, string tipe, int jumlah);
//BONUS
void ubahSkin(Agent_12519 *agent, string tipe);
//TUGAS
void initPokemon(Pokemon *p, string name, int hp, int min, int max);
void printBattleStatus(Pokemon p1, Pokemon p2);
int generateAttack(int min, int max);
void showAttack(Pokemon p);

int main(int argc, char *argv[]) {
	string user, pass;
	char menu, submenu, submenu2;
	Agent_12519 A1, A2, temp;
	string nama, gender, role, tipe;
	int nomor, jumlah;
	srand(time(NULL));
	
	Pokemon p1, p2;
	int battle_turn, act, att;
	int random;
	
	initData(&A1);
	initData(&A2);
	
	while(1){
		system("cls");
		printf("\t=== LOGIN [RIOT] ===\n");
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
		showMenu();
		menu = getche(); getch(); 
		switch(menu)
		{
			case '1':
				if(cekFull(A1,A2) == true){
					printf("\n\t[!] Anda Sudah Menginputkan Semua Data [!]");
				}else{
					printf("\n\t\t--- Input Data Agent ---\n");
					while(1){
						printf("\n\tMasukkan Nama Agent\t: ");fflush(stdin);gets(nama);
						if(strcmp(nama,"-")==0 || strlen(nama)==0){
							printf("\n\t[!] Inputan Tidak Boleh Kosong atau '-' [!]\n");
						}else{
							break;
						}
					}
					
					while(1){
						printf("\n\tMasukkan Gender Agent (Pria | Wanita)\t: ");fflush(stdin);gets(gender);
						if(strcmpi(gender,"Pria") !=0 && strcmpi(gender,"Wanita") != 0){
							printf("\n\t[!] Inputan Salah [!]\n");
						}else{
							break;
						}
					}
					
					while(1){
						printf("\n\tMasukkan Role Agent (Duelist | Initiator | Sentinel | Controller)\t: ");fflush(stdin);gets(role);
						if(strcmpi(role,"Duelist") !=0 && strcmpi(role,"Initiator") != 0 && strcmpi(role,"Sentinel") != 0 && strcmpi(role,"Controller") != 0){
							printf("\n\t[!] Inputan Salah [!]\n");
						}else{
							break;
						}
					}
				
					nomor = rand()%(99-1+1)+1;	
					
					printf("\n\t\t--- Input Skin Weapon ---\n");
					
					while(1){
						printf("\n\tMasukkan Tipe Skin (Deluxe | Exclusive)\t: ");fflush(stdin);gets(tipe);
						if(strcmp(tipe,"Deluxe") !=0 && strcmp(tipe,"Exclusive")){
							printf("\n\t[!] Inputan Salah [!]\n");
						}else{
							break;
						}
					}
					
					while(1){
						printf("\n\tMasukkan Jumlah Skin\t: ");scanf("%d", &jumlah);
						if(jumlah<=0){
							printf("\n\t[!] Inputan Harus Tidak Boleh Kurang dari atau Sama Dengan '0' [!]\n");
						}else{
							break;
						}
					}
					
					if(A1.skin.jumlah == 0)
					{
						inputData(&A1, nama, gender, role, nomor, tipe, jumlah);
					}
					else
					{
						inputData(&A2, nama, gender, role, nomor, tipe, jumlah);			
					}	
					printf("\n\t[!] Berhasil Menginputkan Data [!]");	
				}	
			break;
			
			case '2':
				if(cekEmpty(A1, A2) == true)
				{
					printf("\n\t[!] Anda Belum Menginputkan Data [!]");
				}
				else
				{
					printf("\n\t--- Tampil Data Agent ---\n");
					if(A1.skin.jumlah != 0)
						tampilData(A1);
						
					if(A2.skin.jumlah != 0)
						tampilData(A2);
				}
			break;
			
			case '3':
				if(cekEmpty(A1, A2) == true)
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
								initData(&A1);
								initData(&A2);
								printf("\n\t[-] Berhasil Mereset Semua Data [-]");
							break;
							
							case '2' :
								printf("\n\tMasukkan Nama Agent\t: ");fflush(stdin);gets(nama);
								if(strcmp(nama,A1.nama)==0){
									hapusData(&A1);
									printf("\n\t[-] Berhasil Mereset Data Agent Pertama[-]\n");
								}else if(strcmp(nama,A2.nama)==0){
									hapusData(&A2);
									printf("\n\t[-] Berhasil Mereset Data Agent Kedua[-]\n");
								}else{
									printf("\n\t[!] Nama Agent Tidak Ada [!]");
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
				if(cekEmpty(A1, A2) == true)
				{
					printf("\n\t[!] Anda Belum Menginputkan Data [!]");
				}
				else
				{
					printf("\n\t--- [Ubah Tipe Skin] ---");
					printf("\n\tMasukkan Nama Agent\t: ");fflush(stdin);gets(nama);	
					if(strcmp(nama,A1.nama)==0) temp = A1;
					else if(strcmp(nama, A2.nama)==0) temp = A2;
					else
					{
						printf("\n\t[!] Nama Agent Tidak Ada [!]");
						break;
					}
					do{
						system("cls");
						menuUbah(); submenu2 = getche(); getch();
						switch(submenu2){
							case '1' :
								ubahSkin(&temp, "Deluxe");
			                    if(strcmp(nama, A1.nama) == 0) A1 = temp;
			                    else A2 = temp;
							break;
							
							case '2' :
								ubahSkin(&temp, "Exclusive");
			                    if(strcmp(nama, A1.nama) == 0) A1 = temp;
			                    else A2 = temp;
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
				initPokemon(&p1, "Pikachu", 1000, 75, 100);
				initPokemon(&p2, "Chamander", 1000, 50, 130);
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
	printf("\n=== [UGD RECORD (VALORANT)] ===\n");
	printf("\n1. Masukkan Data Agent");
	printf("\n2. Show Data Agent");
	printf("\n3. Reset Data Agent");
	printf("\n\n=== [BONUS] ===\n");
	printf("\n4. Ubah Data Agent");
	printf("\n\n=== [TUGAS POKEMON] ===\n");
	printf("\n5. Enter Battle");
	printf("\n\n[ESC] Keluar Program");
	printf("\n>>> ");
}

void menuReset()
{
	printf("\n        --- [Reset Data Agent] ---\n");
	printf("\n1. Reset Semua Data Agent");
	printf("\n2. Reset Salah Satu Data Agent");
	printf("\n[ESC] Keluar Menu Reset Data Agent");
	printf("\n>>> ");
}

void menuUbah()
{
	printf("\n        --- [Ubah Tipe Skin] ---");
	printf("\n1. Deluxe");
	printf("\n2. Exclusive");
	printf("\n[ESC] Keluar Menu Update Tipe Skin");
	printf("\n>>> ");
}

void initData(Agent_12519 *A)
{
	strcpy((*A).nama,"-");
	strcpy((*A).gender,"-");
	strcpy((*A).role,"-");
	(*A).nomor = 0;
	strcpy((*A).skin.tipe,"-");
	(*A).skin.jumlah = 0;
}

bool cekEmpty(Agent_12519 A1, Agent_12519 A2)
{
	return (strcmp(A1.nama, "-") == 0 && strcmp(A2.nama, "-") == 0);
}

bool cekFull(Agent_12519 A1, Agent_12519 A2)
{
	return (strcmp(A1.nama, "-") != 0 && strcmp(A2.nama, "-") != 0);
}

void tampilData(Agent_12519 A)
{
	printf("\n\t\t[*] Data Agent");
	printf("\n\t\t\tRole Agent\t: %s", A.role);
	printf("\n\t\t\tGender Agent\t: %s", A.gender);
	printf("\n\t\t\tNama Agent\t: %s", A.nama);
	printf("\n\t\t\tNomor Agent\t: %d", A.nomor);
	printf("\n\n\t\t\t--- Tampil Skin Weapon ---\n");
	printf("\n\t\t\t\tTipe Skin\t: %s", A.skin.tipe);
	printf("\n\t\t\t\tJumlah Skin\t: %d", A.skin.jumlah);
}

void hapusData(Agent_12519 *A){
	inputData(&(*A), "-", "-", "-", 0, "-", 0);
}

void inputData(Agent_12519 *A, string nama, string gender, string role, int nomor, string tipe, int jumlah)
{
	strcpy(A->nama, nama);
	strcpy(A->gender, gender);
	strcpy(A->role, role);
	A->nomor = nomor;
	strcpy(A->skin.tipe, tipe);
	A->skin.jumlah = jumlah;
}

//BONUS
void ubahSkin(Agent_12519 *agent, string tipe) 
{
    if(strcmp(agent->skin.tipe, tipe) == 0) 
	{
        printf("\n\t[!] Tidak Bisa Mengubah Ke Tipe Ini [!]\n");
        return;
    }
    while(1) 
	{
        printf("\n\tMasukkan Jumlah Skin: ");scanf("%d", &agent->skin.jumlah);
        if(agent->skin.jumlah <= 0) 
		{
            printf("\n\t[!] Inputan Harus Tidak Boleh Kurang dari atau Sama Dengan '0' [!]\n");
        }
		else 
		{
            strcpy(agent->skin.tipe, tipe);
            printf("\n\t[!] Berhasil Mengubah Tipe & Jumlah Skin [!]\n");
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
