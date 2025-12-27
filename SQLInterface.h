#pragma once
 
#include "StuInfo.h"
#include "cstringt.h"

#define SQL_MAX 256
class SQLInterface
{
public:
	MYSQL_RES* res; //Result
	MYSQL_ROW row;
	MYSQL mysqlCon; //Connection object
	char sql[SQL_MAX]; //SQL语句

	bool Connect_MySQL();//连接数据库
	vector<StuInfo> Get_All_Info();//获取全部信息
	bool Add_Info(StuInfo Info);//添加学生信息
	bool Del_Info(StuInfo Info);//删除学生信息
	bool Update_Info(StuInfo old_Info, StuInfo new_Info);//更新学生信息
	vector<StuInfo> Select_Info(CString name); //查找学生信息
	void Close_MySQL();//关闭数据库连接
};

