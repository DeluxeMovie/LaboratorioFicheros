/*****************************************************************************************************
*   * FECHA: 11/11/2025 
*   * AUTOR: Angel Daniel Garcia Santana
*   * MATERIA: SISTEMAS OPERATIVOS - PONTIFICIA UNIVERSIDAD JAVERIANA
*   * DOCENTE: JOHN CORREDOR
*   * DESCRIPCIÓN: Programa que pide por teclado un directorio para poder analizar sus ficheros y su 
*   * tamaño en bytes
******************************************************************************************************/
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/mman.h>
#include <fcntl.h>
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>

#include <dirent.h> /*Se agrega esta linea para que acepte DIR*/

int main(){
	DIR *d;
	char nomdir[90], nomfich[90];
	struct stat datos;
	struct dirent *direc;

	printf("Introduzca el Nombre de un Directorio: ");
	fgets(nomdir,sizeof(nomdir),stdin); //Obtener la dirección del directorio ingresado
	nomdir[strlen(nomdir)-1]='\0';
	// Si no se encuentra la dirección mostrar por pantalla un error
	if ((d=opendir(nomdir))==NULL) {
		printf("El directorio no existe\n");
		return -1;
	} 
	//Ciclo para poder rescatar la información del directorio
	while ((direc=readdir(d)) != NULL){
		strcpy(nomfich, nomdir);	//Copiar lo que está en nomfich en nomdir
		strcat(nomfich, "/"); 		//Ponerle un / a la variable almacenada en nomfich
		strcat(nomfich, direc->d_name); 
		stat(nomfich, &datos);
		if (S_ISREG(datos.st_mode)) //leer los datos 
			//imprimir por pantalla los archivos dentro del directorio y el tamaño 
			printf("Nombre: %s\t| Tamaño: %ld\n",direc->d_name,datos.st_size);
	} /*FIn del ciclo while*/
	closedir(d); //Cerrar el directorio
}
