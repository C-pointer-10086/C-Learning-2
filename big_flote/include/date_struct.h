#ifndef date_struct_h
#define date_struct_h
#include<stdint.h>
#include<sys/types.h>
	typedef enum{
                NEGATIVE=-1,//负
                ZERO,//0
                POSITIVE//正
        }sign_t;
        _Static_assert(NEGATIVE == -1, "sign_t negative must be -1");
        _Static_assert(ZERO     ==  0, "sign_t zero must be 0");
        _Static_assert(POSITIVE ==  1, "sign_t positive must be 1");

        typedef struct{
                uint64_t len;//数的位数不算小数点
                uint64_t capacity;//已分配容量以数位为单位
                uint64_t fractional_digits;//小数部分长度不带小数点
                char * digits;//数本身不带小数点0是最低位
                sign_t sign;//正负
        }number_t;

        typedef struct{
                char *input;//输入的内容
                ssize_t len;//输入的字符数(算上\0)
        }input_user_t;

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
