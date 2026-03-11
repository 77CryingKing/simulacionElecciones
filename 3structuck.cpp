#include <iostream>
#include <string.h>
#include <stdio.h>
#include <conio.h>
using namespace std;


struct candidato{
	char nomcan[20],partido[20];
	int votoobtenido;
};

struct eleccion{
	char nomestado[10];
	int votantes,validos,nulos,centros,mesas;
	struct candidato gobernadores[10];
	int Ncandi;
	
};
int buscar(struct eleccion estados[24],char parti[20],int n,int m){
	for(int i=0;i<m;i++){
	if(strcmp(parti,estados[n].gobernadores[i].partido)==0)return 0;
	
	} return 1;
}




void cargar(struct eleccion estados[24]){
	for(int i=0;i<3;i++){
		fflush(stdin);
		cout<<"ingrese el nombre del estado:";       gets(estados[i].nomestado);
		cout<<"ingrese el numero de votantes:";      cin>>estados[i].votantes;
		cout<<"ingrese los votos validos:";      cin>>estados[i].validos;
			cout<<"ingrese los votos nulos:";      cin>>estados[i].nulos;
	//	cout<<"ingrese el numero de centros votacion:";      cin>>estados[i].centros;
	//	cout<<"ingrese los numeros de mesas:";      cin>>estados[i].mesas;
		
		do{
		cout<<"ingrese el numero de candidatos";       cin>>estados[i].Ncandi;
		if(estados[i].Ncandi<2 or estados[i].Ncandi>10){
			puts("numero invalido");  getch();
		}
	}while(estados[i].Ncandi<2 or estados[i].Ncandi>10);
	int j=0;
		fflush(stdin);
		for( j=0;j<estados[i].Ncandi;j++){
			char parti[20];
			cout<<"ingrese el nombre del candidato:";       cin>>estados[i].gobernadores[j].nomcan;fflush(stdin);
			int w;
			do{
			cout<<"ingrese el nombre del partido:";    gets(parti);
			w=buscar(estados,parti,i,estados[i].Ncandi);
			if(w==0)puts("ya hay");   getch();
			}while(w==0);
			
			strcpy(estados[i].gobernadores[j].partido,parti);
			puts("ingrese el numero de votos obtenidos");  cin>>estados[i].gobernadores[j].votoobtenido;
			}
		}}
	
void buscarparti(struct eleccion estados[24]){
	fflush(stdin);
	char partib[15]; int suma=0;
	puts("ingrese el nombre del partido a buscar:"); gets(partib);
	for(int i=0;i<24;i++){
		for(int j=0;j<10;j++){
			if(strcmp(estados[i].gobernadores[j].partido,partib)==0){
				suma=suma+estados[i].gobernadores[j].votoobtenido;
			}
		}
	}
	cout<<"voto obtenido por el partido a nivel nacional es :"<<suma<<endl;
}

void abstencion(struct eleccion estados[24]){
fflush(stdin);
int total=0,validos=0,nulos=0; int anacional;
	cout<<"abstencion por estado:"<<endl;
	for(int i=0;i<24;i++){int abstencion;
		abstencion=(estados[i].votantes-estados[i].validos-estados[i].nulos)/estados[i].votantes*100;
		cout<<i<<"el estado "<<estados[i].nomestado<<"tiene un % de abstencion de "<<abstencion<<endl;
	}
	cout<<"abstencion nivel nacional:"<<endl;
	for(int i=0;i<24;i++){
		total=total+estados[i].votantes;
		validos=validos+estados[i].validos;
		nulos=nulos+estados[i].nulos;
	}
	anacional=(total-validos-nulos)/total*100;
	cout<<"el % abstencion a nivel nacional es "<<anacional<<endl;
}

void listadoganador(struct eleccion estados[24]){
	fflush(stdin);
	for(int i=0;i<24;i++){
		int cambio;
		struct candidato aux;
		do{cambio=0;
		
		for(int j=0;j<10-1;j++){
			if(estados[i].gobernadores[j].votoobtenido > estados[i].gobernadores[j+1].votoobtenido){
				aux=estados[i].gobernadores[j];
				estados[i].gobernadores[j]=estados[i].gobernadores[j+1];
				estados[i].gobernadores[j+1]=aux;
				cambio=1;
			}
		}
		
		
	}while(cambio==1);
		int porcentaje;
		cout<<"el estado "<<estados[i].nomestado<<" tiene ganador:"<<endl;
		puts(estados[i].gobernadores[0].nomcan);
		puts(estados[i].gobernadores[0].partido);
		porcentaje = (estados[i].validos/estados[i].gobernadores[0].votoobtenido)*100;
	}
}

main(){
	struct eleccion estados[24];
	int op;
	
	do{
	
	cout<<"menu de opciones"<<endl;
	cout<<"1.Cargar"<<endl;
	cout<<"2.Mostrar"<<endl;
	cout<<"3.Listado ganadores"<<endl;
	cout<<"4.Buscar partido"<<endl;
	cout<<"5.Abstencion"<<endl;
	cout<<"6.Candidatos poco votos"<<endl;
	cout<<"7.Salir"<<endl;
	
	cin>>op;
	switch(op){
		case 1: cout<<"cargando datos"<<endl;
		cargar(estados);
		break;
		case 2: cout<<"ganador por estado"<<endl;
		listadoganador(estados);
		break;
		case 3: cout<<"buscar partido politico"<<endl;
		buscarparti(estados);
		break;
		case 4: cout<<"abstencion por estado y nacional"<<endl;
		abstencion(estados);
		break;
		default: cout<<"opcion errada";
	}
}while(op!=8);
}
