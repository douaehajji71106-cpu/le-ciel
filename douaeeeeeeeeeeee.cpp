#include<stdio.h>
#include<stdlib.h>
#include<string.h>
typedef struct cellcontact
{
	char num[50];
	char nom[50];
	struct cellcontact*suivant;
}cellcontact,*liste;
liste ajoutfin(liste l,char nom[50],char num[50]){
	liste nv=(liste)malloc(sizeof(cellcontact));
	strcpy(nv->nom,nom);
	strcpy(nv->num,num);
	nv->suivant=NULL;
	if(l==NULL){
		return nv;
	}
	liste p=l;
	while (p->suivant!=NULL){
		p=p->suivant;
		p->suivant=nv;
		return l;
		
	}
}
		
		void AffichListeRec(liste l){
			if(l==NULL){
				return;
			}
			printf("nom:%s|num:%s\n",l->nom,l->num);
		AffichListeRec(l->suivant);	
		}
		
		
		liste SuppContactIter(char nom[50],liste l){
			liste p,prec;
			if(l==NULL)
			return NULL;
		
		if(strcmp(l->nom,nom)==0){
			p=l;
			l=l->suivant;
			free(p);
			return l;
		}
		prec=l;
		p=l->suivant;
		while(p!=NULL&&strcmp(p->nom,nom)!=0){
			prec=p;
			p=p->suivant;
		}
		if(p!=NULL){
			prec->suivant=p->suivant;
			free(p);
		}return l;
		
	}
		
		int ContactChiffreRec(liste l){
			if(l==NULL){
				return 0;
			}
			if(strchr(l->num,'5')!=NULL)
			return 1+ ContactChiffreRec(l->suivant);
			else{
				return 0+ ContactChiffreRec(l->suivant);
				}
			}
			
			
			int main()
			{
				liste l=NULL;
				int nb;
				l=ajoutfin(l,"DOUAE","27");
				AffichListeRec(l);

	}
