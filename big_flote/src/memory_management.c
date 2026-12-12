#include"date_struct.h"
#include"memory_management.h"
#include<stdint.h>
#include<stdlib.h>

	void*allocate_memory(size_t p){
		void*ptr=malloc(p);
		return ptr;
	}
	error_type_t allocate_memory_digits_capacity(input_user_t*input_user,number_t*output){
		output->digits=malloc((size_t)input_user->len*sizeof(char));
		if(output->digits==NULL){return ERROR_MEMORY_ALLOC;}
		output->capacity=(uint64_t)input_user->len;
		return OK;
	}
	void memory_free_input_user(input_user_t*input_user){
		free(input_user->input);
		input_user->input=NULL;
		free(input_user);
		input_user=NULL;
	}
