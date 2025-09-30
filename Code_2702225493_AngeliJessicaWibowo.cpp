//Angeli Jessica Wibowo NIM 2702225493
#include<stdio.h>
#include<string.h>
#include<stdlib.h>

struct Node{
	char slang;
	char description[500];
	Node *children[26];
	int leaf;
};

Node* create(char slang){
	Node *newNode = (Node*)calloc(1, sizeof(Node));
	if(newNode==NULL) return NULL;
	for(int i = 0; i < 26; i++){
		newNode->children[i]=NULL;
	}
	for(int i = 0; i < 100; i++){
		newNode->description[i]='\0';
	}
	newNode->leaf = 0;
	newNode->slang = slang;
	return newNode;
}

void freeNode(Node *node){
	for(int i = 0; i<26; i++){
		if(node->children[i]!=NULL){
			freeNode(node->children[i]);
		} else{
			continue;
		}	
	}
	free(node);
}

Node *insert(Node *root, char* letter, char sum[500]){
	Node *temp = root;
	
	for(int i=0; letter[i] != '\0'; i++){
		int index = (int)letter[i] - 'a';
		if(temp->children[index]==NULL){
			temp->children[index] = create(letter[i]);
		}
		temp = temp->children[index];
	}
	
	temp->leaf=1;
	strcpy(temp->description, sum);
	return root;
}

int search(Node *root, char *letter){
	Node *temp =root;
	for(int i=0;letter[i]!='\0';i++){
		int index = letter[i]-'a';
		if(temp->children[index]==NULL){
			return -1;
		}
		temp=temp->children[index];
	}
	if(temp!=NULL&&temp->leaf==1){
		return 0;
	}
	return -1;
}

Node *update(Node *root, char *letter, char sum[500]){
	Node *temp =root;
	for(int i=0;letter[i]!='\0';i++){
		int index = letter[i]-'a';
		temp=temp->children[index];
	}
	if(temp!=NULL&&temp->leaf==1){
		strcpy(temp->description, sum);	
		return root;
	}
}

void searchPrint(Node *root, char *letter){
	Node *temp =root;
	for(int i=0;letter[i]!='\0';i++){
		int index = letter[i]-'a';
		temp=temp->children[index];
	}
	if(temp!=NULL&&temp->leaf==1){
		printf("\n\nSlang word 	: %s", letter);
    	printf("\nDescription	: %s", temp->description);
	}
}

int count4 = 1;
void traverse(Node *node, char *slang, int index){
	if(node==NULL){
		return;
	}
	
	if(node->leaf){
		slang[index] = '\0';
		printf("%d. %s\n", count4, slang);
		count4++;
	}
	for(int i=0;i<26;i++){
		if(node->children[i]!=NULL){
			slang[index]=node->children[i]->slang;
			traverse(node->children[i],slang,index+1);
		}
	}
}


int prefix(Node *root, char *slang){
	Node *temp=root;
	int i;
	for(i=0;slang[i]!='\0';i++){
		int index=slang[i]-'a';
		if(temp->children[index]==NULL){
			return 0;
		}
		temp= temp->children[index];
	}
	traverse(temp,slang,i);
	count4 = 1;
	return 1;
}

int count = 0;
void printer(Node *root, char temp[100], int index){
	if(root->leaf){
		temp[index]='\0';
		count++;
		printf("%d. %s\n", count ,temp);
	}
	for(int i=0;i<26;i++){
		if(root->children[i]!=NULL){
			temp[index]=root->children[i]->slang;
			printer(root->children[i],temp,index+1);
		}
	}
}

void printAll(Node *root){
	char temp[100];
	printer(root,temp,0);
	if(count ==0){
				printf("There is no slang word yet in the dictionary.\n");
	}
	count = 0;
}

int choice; 
void menu(){
	printf("\nBoogle's Dictionary\n");
	printf("============================\n");
	printf("1. Release a new slang word\n");
	printf("2. Search a new slang word\n");
	printf("3. View all slang words starting with a certain prefix word\n");
	printf("4. View all slang words\n");
	printf("5. Exit\n");
	printf("Choice: ");
	scanf("%d", &choice); getchar();
}

int main(){
	
	Node *root = create('\0');
	
	do{
		menu();	
		if(choice == 1){
			char input[100];
			int flag1, flag2, pjg;
			do{
				flag1 = flag2 = pjg = 0;
				for(int i = 0; i < 100; i++){
					input[i] = '\0';
				}
				
				printf("Input a new slang word [Must be between 2-100 characters and contains no space]: ");
				gets(input);
				
				pjg = strlen(input);
				if(pjg > 1 && pjg < 101){
					flag1 = 1;
				}
				
				int flagg = 0;
				for(int i = 0; i < pjg; i++){
					if (input[i] == ' '){
						flagg = 1;
					}	
				}
				if(flagg == 0){
					flag2 = 1;
				}
			} while(flag1 == 0 || flag2 == 0);
			
			if (search(root, input) == -1){ //not found (-1)
				int count2 = 0;
				char input2[500];
				do{
					printf("Input a new slang word description [Must be more than 2 words & with the maximum of 500 characters]: ");
					gets(input2);
					for(int i=0;input2[i]!='\0';i++){
						if(input2[i]==' '){
							count2++;
						}
					}
				}while(count2<2);
				root = insert(root, input, input2);	
				printf("\n\nSuccessfully released new slang word.");
				printf("\nPress enter to continue..."); getchar();
			}  
		    else{ //found (0)
		    	int count2 = 0;
				char input2[500];
				do{
					printf("Update the new slang word description [Must be more than 2 words & with the maximum of 500 characters]: ");
					gets(input2);
					for(int i=0;input2[i]!='\0';i++){
						if(input2[i]==' '){
							count2++;
						}
					}
				}while(count2<2);
				root = update(root, input, input2);	
				printf("\n\nSuccessfully updated a slang word.");
				printf("\nPress enter to continue..."); getchar();
			}
		} else if(choice == 2){
			printf("Input a slang word to be searched [Must be between 2-100 characters and contains no space]: ");
			char cari[100];
			gets(cari);
			
			if (search(root, cari) == -1){ //not found (-1)
				printf("\n\nThere is no word \"%s\" in the dictionary.", cari);
				printf("\nPress enter to continue..."); getchar();
			}  
		    else{ //found (0)
		    	searchPrint(root, cari);
				printf("\n\nPress enter to continue..."); getchar();
			}
		} else if (choice == 3){
			printf("Input a prefix to be searched: ");
			char input4[100]; gets(input4);
	
			printf("\nWords stats with \"%s\":\n", input4);
			if(prefix(root, input4) == 0){
				printf("There is no prefix \"%s\" in the dictionary.\n", input4);
			} 
			printf("\nPress enter to continue..."); getchar();
		} else if (choice == 4){
			printf("List of all slang words in the dictionary:\n");
			printAll(root);
			printf("\nPress enter to continue..."); getchar();
		} else{
			printf("That's not a valid choice."); getchar();
		}
	} while(choice!=5);

	printf("Thank you...have a nice day :)"); getchar();
	freeNode(root);
	return 0;
}
