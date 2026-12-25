#include<stdio.h>
#include<stdlib.h>

typedef struct node{
	int date;
	struct node*next;
}node;
node *create(int n){
	node*heat=(node*)malloc(sizeof(node));
	heat->date=n;
	heat->next=NULL;
	node *title=heat;
	for(int i=1;i<n;i++){
		node *newllt=(node*)malloc(sizeof(node));
		newllt->date=i;
		newllt->next=NULL;
		title->next=newllt;
		title=newllt;
	}
	return heat;
}
void pr(node *heat){
	node*start=heat;
	while(start!=NULL){
		printf("%d->",start->date);
		start=start->next;
	}
}
int main(void){
	node *llt=create(100860000);
	pr(llt);
	return 0;
}
