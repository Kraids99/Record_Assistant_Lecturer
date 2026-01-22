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
	string hero_type;
	string role;
	float harga;
	Skin_12519 skin;
}Hero_12519;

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
void initData(Hero_12519 *H);
bool cekEmpty(Hero_12519 H1, Hero_12519 H2);
bool cekFull(Hero_12519 H1, Hero_12519 H2);
void tampilData(Hero_12519 H);
void hapusData(Hero_12519 *H);
void inputData(Hero_12519 *H, string nama, string hero_type, string role, float harga, string tipe, int jumlah);
//BONUS
void ubahSkin(Hero_12519 *H, string tipe);
//TUGAS
void initPokemon(Pokemon *p, string name, int hp, int min, int max);
void printBattleStatus(Pokemon p1, Pokemon p2);
int generateAttack(int min, int max);
void showAttack(Pokemon p);

int main(int argc, char *argv[]) {
	string user, pass;
	char menu, submenu, submenu2;
	Hero_12519 H1, H2, temp;
	string nama, hero_type, role, tipe;
	int jumlah;
	float harga;
	srand(time(NULL));
	
	Pokemon p1, p2;
	int battle_turn, act, att;
	int random;
	
	initData(&H1);
	initData(&H2);
	
	while(1){
		system("cls");
		printf("\t=== LOGIN [MOONTON] ===\n");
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
				if(cekFull(H1,H2) == true){
					printf("\n\t[!] Anda Sudah Menginputkan Semua Data [!]");
				}else{
					printf("\n\t\t--- Input Data Hero ---\n");
					while(1){
						printf("\n\tMasukkan Nama Hero\t: ");fflush(stdin);gets(nama);
						if(strcmp(nama,"-")==0 || strlen(nama)==0){
							printf("\n\t[!] Inputan Tidak Boleh Kosong atau '-' [!]\n");
						}else{
							break;
						}
					}
					
					while(1){
						printf("\n\tMasukkan Hero Type (Fighter | Marksman | Mage | Support | Tanker | Assasin)\t: ");fflush(stdin);gets(hero_type);
						if(strcmpi(hero_type,"Fighter") !=0 && strcmpi(hero_type,"Marksman") != 0 && strcmpi(hero_type,"Mage") != 0 && strcmpi(hero_type,"Support") != 0 && strcmpi(hero_type,"Tanker") != 0&& strcmpi(hero_type,"Assasin") != 0){
							printf("\n\t[!] Inputan Salah [!]\n");
						}else{
							break;
						}
					}
					
					while(1){
						printf("\n\tMasukkan Role Hero (Roamer | Gold | Exp | Midlane | Jungler)\t: ");fflush(stdin);gets(role);
						if(strcmpi(role,"Roamer") !=0 && strcmpi(role,"Gold") != 0 && strcmpi(role,"Exp") != 0 && strcmpi(role,"Midlane") != 0 && strcmpi(role,"Jungler") != 0){
							printf("\n\t[!] Inputan Salah [!]\n");
						}else{
							break;
						}
					}
				
					harga = rand()%(32000-24000+1)+24000;	
					
					printf("\n\t\t--- Input Skin Hero ---\n");
					
					while(1){
						printf("\n\tMasukkan Tipe Skin (Elite | Epic | Legend)\t: ");fflush(stdin);gets(tipe);
						if(strcmpi(tipe,"Elite") !=0 && strcmpi(tipe,"Epic") && strcmpi(tipe,"Legend")){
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
					
					if(H1.skin.jumlah == 0)
					{
						inputData(&H1, nama, hero_type, role, harga, tipe, jumlah);
					}
					else
					{
						inputData(&H2, nama, hero_type, role, harga, tipe, jumlah);			
					}	
					printf("\n\t[!] Berhasil Menginputkan Data [!]");	
				}	
			break;
			
			case '2':
				if(cekEmpty(H1, H2) == true)
				{
					printf("\n\t[!] Anda Belum Menginputkan Data [!]");
				}
				else
				{
					printf("\n\t--- Tampil Data Hero ---\n");
					if(H1.skin.jumlah != 0)
						tampilData(H1);
						
					if(H2.skin.jumlah != 0)
						tampilData(H2);
				}
			break;
			
			case '3':
				if(cekEmpty(H1, H2) == true)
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
								initData(&H1);
								initData(&H2);
								printf("\n\t[-] Berhasil Mereset Semua Data [-]");
							break;
							
							case '2' :
								printf("\n\tMasukkan Nama Hero\t: ");fflush(stdin);gets(nama);
								if(strcmp(nama,H1.nama)==0){
									hapusData(&H1);
									printf("\n\t[-] Berhasil Mereset Data Hero Pertama[-]\n");
								}else if(strcmp(nama,H2.nama)==0){
									hapusData(&H2);
									printf("\n\t[-] Berhasil Mereset Data Hero Kedua[-]\n");
								}else{
									printf("\n\t[!] Nama Hero Tidak Ada [!]");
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
				if(cekEmpty(H1, H2) == true)
				{
					printf("\n\t[!] Anda Belum Menginputkan Data [!]");
				}
				else
				{
					printf("\n\t--- [Ubah Tipe Skin] ---");
					printf("\n\tMasukkan Nama Hero\t: ");fflush(stdin);gets(nama);	
					if(strcmp(nama,H1.nama)==0) temp = H1;
					else if(strcmp(nama, H2.nama)==0) temp = H2;
					else
					{
						printf("\n\t[!] Nama Hero Tidak Ada [!]");
						break;
					}
					do{
						system("cls");
						menuUbah(); submenu2 = getche(); getch();
						switch(submenu2){
							case '1' :
								ubahSkin(&temp, "Elite");
			                    if(strcmp(nama, H1.nama) == 0) H1 = temp;
			                    else H2 = temp;
							break;
							
							case '2' :
								ubahSkin(&temp, "Epic");
			                    if(strcmp(nama, H1.nama) == 0) H1 = temp;
			                    else H2 = temp;
							break;
							
							case '3' :
								ubahSkin(&temp, "Legend");
			                    if(strcmp(nama, H1.nama) == 0) H1 = temp;
			                    else H2 = temp;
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
				initPokemon(&p1, "Bulbasaur", 1000, 75, 130);
				initPokemon(&p2, "Squirtle", 1500, 50, 80);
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
	printf("\n=== [UGD RECORD (MOBILE LEGENDS)] ===\n");
	printf("\n1. Masukkan Data Hero");
	printf("\n2. Show Data Hero");
	printf("\n3. Reset Data Hero");
	printf("\n\n=== [BONUS] ===\n");
	printf("\n4. Ubah Data Hero");
	printf("\n\n=== [TUGAS POKEMON] ===\n");
	printf("\n5. Enter Battle");
	printf("\n\n[ESC] Keluar Program");
	printf("\n>>> ");
}

void menuReset()
{
	printf("\n        --- [Reset Data Hero] ---\n");
	printf("\n1. Reset Semua Data Hero");
	printf("\n2. Reset Salah Satu Data Hero");
	printf("\n[ESC] Keluar Menu Reset Data Hero");
	printf("\n>>> ");
}

void menuUbah()
{
	printf("\n        --- [Ubah Tipe Skin] ---");
	printf("\n1. Elite");
	printf("\n2. Epic");
	printf("\n3. Legend");
	printf("\n[ESC] Keluar Menu Update Tipe Skin");
	printf("\n>>> ");
}

void initData(Hero_12519 *H)
{
	strcpy((*H).nama,"-");
	strcpy((*H).hero_type,"-");
	strcpy((*H).role,"-");
	(*H).harga = 0;
	strcpy((*H).skin.tipe,"-");
	(*H).skin.jumlah = 0;
}

bool cekEmpty(Hero_12519 H1, Hero_12519 H2)
{
	return (strcmp(H1.nama, "-") == 0 && strcmp(H2.nama, "-") == 0);
}

bool cekFull(Hero_12519 H1, Hero_12519 H2)
{
	return (strcmp(H1.nama, "-") != 0 && strcmp(H2.nama, "-") != 0);
}

void tampilData(Hero_12519 H)
{
	printf("\n\t\t[*] Data Hero");
	printf("\n\t\t\tNama Hero\t: %s", H.nama);
	printf("\n\t\t\tType Hero\t: %s", H.hero_type);
	printf("\n\t\t\tRole Hero\t: %s", H.role);
	printf("\n\t\t\tHarga Hero\t: %.2f", H.harga);
	printf("\n\n\t\t\t--- Tampil Skin Hero ---\n");
	printf("\n\t\t\t\tTipe Skin\t: %s", H.skin.tipe);
	printf("\n\t\t\t\tJumlah Skin\t: %d", H.skin.jumlah);
}

void hapusData(Hero_12519 *H){
	inputData(&(*H), "-", "-", "-", 0, "-", 0);
}

void inputData(Hero_12519 *H, string nama, string hero_type, string role, float harga, string tipe, int jumlah)
{
	strcpy(H->nama, nama);
	strcpy(H->hero_type, hero_type);
	strcpy(H->role, role);
	H->harga = harga;
	strcpy(H->skin.tipe, tipe);
	H->skin.jumlah = jumlah;
}

//BONUS
void ubahSkin(Hero_12519 *H, string tipe)
{
	if(strcmp(H->skin.tipe, tipe) == 0)
	{
		printf("\n\t[!] Tidak Bisa Mengubah Ke Tipe Ini [!]\n");
		return;
	}
	while(1)
	{
		printf("\n\tMasukkan Jumlah Skin: "); scanf("%d", &H->skin.jumlah);
		if(H->skin.jumlah <= 0)
		{
			printf("\n\t[!] Inputan Harus Tidak Boleh Kurang dari atau Sama Dengan '0' [!]\n");
		}
		else
		{
			strcpy(H->skin.tipe, tipe);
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
    printf("\n\t|%s|     vs      |%s|", p1.name, p2.name);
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
