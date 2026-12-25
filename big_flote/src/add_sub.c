#include<stdlib.h>
#include<stdint.h>
#include"add_sub.h"

static inline sign_t sign_product(number_t*addend1,number_t*addend2){
	sign_t result=(sign_t)(addend1->sign*addend2->sign);
	return result;
}

int allocate_sum(number_t*addend1,number_t*addent2,number_t*sum){
	sum->digits=malloc((addend1->len+addend2->len)*sizeof(char));
	if(sum->digits){return 1;} 
	return 0;
}

static inline int compare(number_t*addend1,number_t*addend2){
	if(addend1->len-addend1->fractional_digits>addend2->len-addend2->fractional_digits){return 1;}
	if(addend1->len-addend1->fractional_digits<addend2->len-addend2->fractional_digits){return 2;}

	for(int64_t i=(int64_t)addend1->len-1,j=(int64_t)addend2->len-1;j>=0;i--,j--){
		if(i<0){break;}
		if(addend1->digits[i]==addend2->digits[j]){;}else
		if(addend1->digits[i]>addend2->digits[j]){return 1;}else{return 2;}
	}
	if(addend1->fractional_digits==addend2->fractional_digits){return 0;}
	if(addend1->fractional_digits>addend2->fractional_digits){return 1;}
	return 2;
}


