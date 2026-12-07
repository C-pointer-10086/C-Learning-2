all required standard libraries:
				#include<stdio.h>
				#include<stdint.h>//固定宽度整数
				#include<stdlib.h>//内存管理
				#include<sys/types.h>//ssize_t

data structure_number:             //在本大数运算程序中一个数具体的数据
date_struct.h
	#ifndef date_struct_h
	#define date_struct_h
	typedef struct{
		uint64_t len;//数的位数不算小数点
		uint64_t capacity;//已分配容量以数位为单位
		uint64_t fractional_digits;//小数部分长度不带小数点
		signed char * digits;//数本身不带小数点0是最低位
		sign_t sign;//正负
	}number_t;

	typedef enum{
		NEGATIVE=-1,//负
		ZERO,//0
		POSITIVE//正
	}sign_t;
	_Static_assert(NEGATIVE == -1, "sign_t negative must be -1");
	_Static_assert(ZERO     ==  0, "sign_t zero must be 0a");
	_Static_assert(POSITIVE ==  1, "sign_t positive must be 1");

data struct_input:
	typedef struct{
		char *input;//输入的内容
		ssize_t len;//输入的字符数(算上\n)
	}input_user_t

date struct_error:
	typedef enum{
		OK,//正常
		ERROR_MEMORY_ALLOC,//内存分配失败
		ERROR_SIGN_ONLY,//单独正负号
		ERROR_MULTIPLE_DECIMAL_POINTS,//多个小数点
		ERROR_MULTIPLE_SIGNS,//多个正负号
		ERROR_INVALID_CHARACTER,//包含非法字符
		ERROR_LEADING_DECIMAL,//单独小数点
		ERROR_INVALID_CONTENT//内容非法
	}error_type_t;
	#endif
input.h
	#include"date_struct.h"
	#ifndef input_h
	#define input_h

	error_type_t get_input(input_user_t *input_user);//获取输入
	error_type_t input_validation(input_user_t*input_user);//检测输入是否非法
	error_type_t input_conversion(input_user_t*input_user,number_t*output_number);//将字符串转为数字
	void input_wrapper(input_nser_t*input_user,number_t*output_number,char*output);

	#endif

input.c
	#include<stdio.h>
	#include<stdint.h>
	#include<stdlib.h>
	#include<sys/types.h>
	#include"input.h"
	#include<date_struct.h>

	error_type_t get_input(input_user_t*input_user){
		getline;
		/*赋值给input_user
		 *接着处理各种报错
		*/
	}
allocate_memory.h
	#include"date_struct.h"
	#ifndef allocate_memory_h
	#define allocate_memory_h

	error_type_t allocate_memory__input_user(void ** input_user);
	error_type_t allocate_memory__number(void ** number);

	#endif
