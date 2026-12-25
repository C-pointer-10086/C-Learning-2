#include<stdio.h>
#include<stdlib.h>
typedef struct node{
        int num;
        struct node *next;
        void (*colour)(char*);
}node_t;
void RED(char *colour){
	printf("\033[31m%s\033[0m",colour);
}
void ORANGE(char *colour){
	printf("\033[38;2;255;165;0m%s\033[0m",colour);
}
void YELLOW(char *colour){
	printf("\033[33m%s\033[0m",colour);
}
void GREEN(char*colour){
	printf("\033[32m%s\033[0m",colour);
}
void CYAN(char*colour){
	printf("\033[36m%s\033[0m",colour);
}
void BLUE(char *colour){
	printf("\033[34m%s\033[0m",colour);
}
void PURPLE(char*colour){
	printf("\033[35m%s\033[0m",colour);
}
node_t*find(int num,node_t*head){
	node_t*new_head=head;
	do{
		if(new_head->num!=num){
			new_head=new_head->next;
		}else{return new_head;}
	}while(1);
}
void pr(node_t*head,const char*song[]){
	node_t*new_head=head;
	for(int i=1;i<=7;i++){
		new_head->colour((char*)song[i-1]);
		new_head=new_head->next;
	}
	printf("\n");
}

int main(void){
	const char *song[]={"阳","光","彩","虹","小","白","马"};
	void (*colour[7])(char*)={RED,ORANGE,YELLOW,GREEN,CYAN,BLUE,PURPLE};
	node_t *head=(node_t*)malloc(sizeof(node_t));
	node_t *new_head=head;
	head->next=NULL;
	head->num=1;
	head->colour=colour[0];
	for(int i=2;i<=7;i++){
		node_t *new_node=(node_t*)malloc(sizeof(node_t));
		new_node->num=i;
		new_node->colour=colour[i-1];
		new_node->next=NULL;
		new_head->next=new_node;
		new_head=new_node;
		if(i==7){
			new_node->next=head;
		}
	}
	while(1){
		for(int i=1;i<=7;i++){
			node_t* output=find(i,head);
			pr(output,song);
		}
	}
return 0;

}


