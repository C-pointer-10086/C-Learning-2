#ifndef input_h
#define input_h
#include"date_struct.h"
	error_type_t getline_input(input_user_t*input_user);
	error_type_t input_validation(input_user_t*input_user);
	error_type_t input_conversion(input_user_t*input_user,number_t*output_number);
	void input_wrapper(input_user_t*input_user,number_t*output_number,char*output);
#endif
