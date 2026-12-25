#include<stdio.h>
#include<stdlib.h>
#include<stdint.h>
#include<stdbool.h>
#include<sys/types.h>
#include"date_struct.h"
#include"input.h"
#include"memory_management.h"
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

/*
 * 输入校验：检查用户输入是否为合法的十进制数字字符串
 * 约定：input 以 '\n' 结尾（getline 语义），len 为含 '\n' 的长度
 * 返回 OK 表示合法，否则返回对应的错误类型
 */
error_type_t input_validation(input_user_t* input_user) {
    /* 1. 空输入 / 未以换行结尾：说明输入流异常或被截断，内容不可信 */
    if (input_user->input[0] == '\n' || input_user->input[(int)input_user->len - 1] != '\n') {
        return ERROR_INVALID_CONTENT;
    }

    /* 2. 前导零：首位是 '0' 时，后面只允许跟小数点或结束（如 0、0.5）
          拦截 012、00 这类非法写法 */
    if (input_user->input[0] == '0' && input_user->input[1] != '.' && input_user->input[1] != '\n') {
        return ERROR_INVALID_CONTENT;
    }

    /* 3. 带符号的前导零：符号后是 '0' 时，同样只允许跟小数点或结束（如 +0、-0.5）
          拦截 +01、-00 这类非法写法 */
    if ((input_user->input[0] == '-' || input_user->input[0] == '+') &&
        input_user->input[1] == '0' &&
        input_user->input[2] != '\n' && input_user->input[2] != '.') {
        return ERROR_INVALID_CONTENT;
    }

    int sign = 0, decimal_point = 0;

    /* 4. 只有符号没有数字：如 "+"、"-" 单独输入 */
    if ((input_user->input[0] == '+' || input_user->input[0] == '-') && input_user->input[1] == '\n') {
        return ERROR_SIGN_ONLY;
    }

    /* 5. 小数点开头：如 ".5"，要求必须写成 "0.5" */
    if (input_user->input[0] == '.') {
        return ERROR_LEADING_DECIMAL;
    }

    /* 6. 逐字符扫描（不含末尾 '\n'）：统计符号和小数点数量，遇到非数字/符号/小数点即判非法 */
    for (int i = 0; i <= (int)input_user->len - 2; i++) {
        if (input_user->input[i] >= '0' && input_user->input[i] <= '9') {
            ;  /* 数字合法，无需处理 */
        } else if (input_user->input[i] == '-' || input_user->input[i] == '+') {
            sign++;
        } else if (input_user->input[i] == '.') {
            decimal_point++;
        } else {
            return ERROR_INVALID_CHARACTER;  /* 出现字母、空格等非法字符 */
        }

        /* 7. 符号出现两次及以上：如 "1-2"、"+-5" */
        if (sign >= 2) { return ERROR_MULTIPLE_SIGNS; }

        /* 8. 小数点出现两次及以上：如 "1.2.3" */
        if (decimal_point >= 2) { return ERROR_MULTIPLE_DECIMAL_POINTS; }
    }

    /* 9. 符号不在首位：如 "1-2" 中的 '-'（此时 sign==1 但首位不是符号） */
    if (sign == 1 && (input_user->input[0] != '+' && input_user->input[0] != '-')) {
        return ERROR_INVALID_CONTENT;
    }

    /* 10. 小数点相关的位置错误：
           - 以小数点结尾：如 "123."
           - 小数点后无有效数字（末位是 '0' 且前面是小数点的情况已被前导零规则覆盖，
             这里主要拦截 "123.0" 这类尾随零，以及小数点在末尾） */
    if (decimal_point == 1) {
        if (input_user->input[(int)input_user->len - 2] == '.' || input_user->input[(int)input_user->len - 2] == '0') {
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

	static inline int error_choose(char *remind){
    int error_choice = 0;
    printf("\033[31m%s\033[0m\n", remind);

    while (1) {
        printf("你可选择\033[92m重试(1)\033[0m或者\033[91m放弃(2)\033[0m:");
        if (scanf("%d", &error_choice) != 1) {
            error_choice = 0;
        }

        int c;
        while ((c = getchar()) != '\n' && c != EOF) {
        }

        if (c == EOF) {
            clearerr(stdin);
            printf("退出请按二，本程序任意输入处都不支持ctrl+D\n");
            continue;
        }

        if (error_choice == 1) return 0;
        if (error_choice == 2) return 1;

        printf("\033[3m请输入正确选项\033[0m\n");
    }
}

	int input_wrapper(number_t**output_number,char*msg){

		input_user_t*input=NULL;
		*output_number=NULL;
		int error_choice;
		{
			int error_input=0;
			int error_output=0;
			int error_choice;

			ALLOCATE:
			if(input!=NULL){free(input);}
			if(*output_number!=NULL){free(*output_number);}
			ALLOCATE_MEMORY(input,sizeof(input_user_t),error_input);
			ALLOCATE_MEMORY(*output_number,sizeof(number_t),error_output);

			if(error_input==1||error_output==1){

			error_choice=error_choose("we need some error");

			if(error_choice==0){goto ALLOCATE;}else{free(input);free(*output_number);return 1;}

			}
		}

		{
			printf("\033[47m\033[30m%s\033[0m\n",msg);//用户提示词

			getinput: ;
			error_type_t error_num =get_input(input);

			if(error_num!=OK){
				error_choice=error_choose("we need some error");
				if(error_choice==0){goto getinput;}else{free(input);free(*output_number);return 1;}
			}

			error_num=input_validation(input);

			if(error_num!=OK){
				error_choice=error_choose("输入非法");
				if(error_choice==0){free(input->input);input->input=NULL;goto getinput;}else{memory_free_input_user(input);free(*output_number);return 1;}
			}

			allocate_number:
			if(allocate_memory_digits_capacity(input,*output_number)!=OK){
				error_choice=error_choose("we need some error");
				if(error_choice==0){goto allocate_number;}else{memory_free_input_user(input);free(*output_number);return 1;}
			}
		}
		input_conversion(input,*output_number);
		memory_free_input_user(input);
		return 0;
	}


