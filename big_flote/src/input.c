#include<stdio.h>
#include<stdlib.h>
#include<stdint.h>
#include<sys/types.h>
#include"date_struct.h"
#include"input.h"
	error_type_t get_input(input_user_t *input_user){
		char *line=NULL;
		size_t cap=0;
		ssize_t len;
		len =getline(&line,&cap,stdin);
		if(len==-1){
			free(line);
			return ERROR_MEMORY_ALLOC;
		}
		input_user->len=len;
		input_user->input=line;
		line=NULL;
		return OK;
	}
	error_type_t input_validation(input_user_t*input_user){
		if(input_user->input[0]=='\n'||input_user->input[(int)input_user->len-1]!='\n'){return ERROR_INVALID_CONTENT;}
		
		int sign=0,decimal_point=0;
		if((input_user->input[0]=='+'||input_user->input[0]=='-')&&input_user->input[1]=='\n'){
			return ERROR_SIGN_ONLY;
		}
		if(input_user->input[0]=='.'){
			return ERROR_LEADING_DECIMAL;
		}
		for(int i=0;i<=(int)input_user->len-2;i++){
			if(input_user->input[i]>='0'&&input_user->input[i]<='9'){;}
			else if(input_user->input[i]=='-'||input_user->input[i]=='+'){
				sign++;
			}else if(input_user->input[i]=='.'){
				decimal_point++;
			}else{return ERROR_INVALID_CHARACTER;}
		if(sign>=2){return ERROR_MULTIPLE_SIGNS;}
		if(decimal_point>=2){return ERROR_MULTIPLE_DECIMAL_POINTS;}
		}
		if(sign==1&&(input_user->input[0]!='+'&&input_user->input[0]!='-')){
			return ERROR_INVALID_CONTENT;
		}
		if(decimal_point==1){
			if(input_user->input[(int)input_user->len-2]=='.'||input_user->input[(int)input_user->len-2]=='0'){
			return ERROR_INVALID_CONTENT;
			}
		}
		return OK;
	}

	error_type_t input_conversion(input_user_t*input_user,number_t*output_number){

		char start=0;

		if((input_user->input[0]=='-'||input_user->input[0]=='+')&&input_user->input[1]=='0'&&input_user->input[2]=='\n'){
			goto zero_process;
		}else
		if(input_user->input[0]=='-'){output_number->sign=NEGATIVE;start=1;}else
		if(input_user->input[0]=='0'&&input_user->input[1]=='\n'){
			goto zero_process;
		}else if(input_user->input[0]=='+'){
			output_number->sign=POSITIVE;
			start=1;
		}else{output_number->sign=POSITIVE;}

		output_number->fractional_digits=0;
		for(int64_t i=(int64_t)input_user->len-2,j=1;i>=start;i--,j++){
			if(input_user->input[i]=='.'){j--;output_number->fractional_digits=j;continue;}
			output_number->digits[j-1]=input_user->input[i]-'0';
			output_number->len=(uint64_t)j;
		}
		return OK;
		zero_process:
		output_number->sign=ZERO;
                output_number->fractional_digits=0;
                output_number->digits[0]=0;
		output_number->len=1;
                        return OK;
	}

	void input_wrapper(input_user_t*input_user,number_t*output_number,char*output){
		;
	}
