	#ifndef memory_management_h
        #define memory_management_h
        #include"date_struct.h"

        #define ALLOCATE_MEMORY(ptr, size,error)                   \
                        do{						\
                                void*new_ptr=allocate_memory((size));\
                                (ptr)=new_ptr;                     \
                                (error)=0;                           \
                                if(ptr==NULL){(error)=1;}           \
                        }while(0)

        void*allocate_memory(size_t p);
	error_type_t allocate_memory_digits_capacity(input_user_t*input_user,number_t*output);
	void memory_free_input_user(input_user_t*input_user);


        #endif
