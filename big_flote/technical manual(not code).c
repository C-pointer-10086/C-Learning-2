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
	int input_wrapper(number_t*output_number,char*msg);//总封装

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
		NOTE:要事先给input_user这个指针 malloc
	}
	error_type_t input_validation(input_user_t*input_user){
		NOTE:如果非法输入后续要free
	}
	error_type_t input_conversion(input_user_t*input_user,number_t*output_number){
		NOTE:outout_number这个指针得先 malloc，且digits capacity都得提前搞好
	}
	//wrappr 没特别要注意的，但须确保(不确保也行，因为是给用户看的)msg提示要正确

memory_management.h
	#ifndef memory_management_h
        #define memory_management_h
        #include"date_struct.h"

        #define ALLOCATE_MEMORY(ptr,size,error)                   \
                        do{                                        \
                                void*new_ptr=allocate_memory(size);\
                                (ptr)=new_ptr;                     \
				error=0;			   \
				if(ptr==NULL){(error)=1}	   \
				new_ptr==NULL;			   \
                        }while(0)    NOTE:ptr必须是个指针，size要么sizeofinput_user_t||number_t,error要求没那么高，存错误码的，自己看情况办，你完全可以改成error_type_t类型，我反正是用int

        void*allocate_memory(size_t p);//通用指针初始赋值
        error_type_t allocate_memory_digits_capacity(input_user_t*input_user,number_t*output);//进一步赋值
        void memory_free_input_user(input_user_t*input_user);//释放不用的input_user
	NOTE:千万不得将其用在除input.c 中的wrapper之外，因为这三个函数未做处理异常情况，调用前须确保不会有异常情况，理论上可以优化为内联函数，但我懒得改了🙃🙃🙃

        #endif

