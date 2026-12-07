#include<stdio.h>
#include<stdlib.h>
typedef struct un{
                int *h;
        }un;
        typedef struct unn{
                un *a;
                int b;
                int c;
        }unn;
int ma(unn *e,int f){
	if(f<=e->b){return 1;}
		int *add=realloc(e->a->h,f*sizeof(int));
		if(add==NULL){return -1;}
		e->a->h=add;
o		e->b=f;
		return 1;
}
void mall(void **dddd){
	*dddd=malloc(sizeof(unn));
}
int main(void){
	unn *d;
	void **dddd=(void **)&d;
	mall(dddd);
	if(d==NULL){return 1;}
	d->a=malloc(sizeof(un));
	if(d->a==NULL){return 1;}
	int *add=malloc(sizeof(int));
	if(add==NULL){return 2;}
	d->a->h=add;
	d->a->h[0]=1;
	d->b=1;
	ma(d,10086);
	for(int i=0;i<=10085;i++){
		d->a->h[i]=i;
	}
	for(int i=0;i<=10086-1;i++){
		printf("%d\n",d->a->h[i]);
	}
	return 0;
}

