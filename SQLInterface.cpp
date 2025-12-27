#include "pch.h"
#include "SQLInterface.h"
#include "StuInfo.h"

bool SQLInterface::Connect_MySQL()
{
    mysql_init(&mysqlCon);//连接数据库
    //连接数据库,参数依次为：连接对象，主机地址，用户名，密码，数据库名，端口号，unix_socket，clientflag
	if (!mysql_real_connect(&mysqlCon, "localhost", "root", "0221", "StuInfo", 3306, NULL, 0)) {
		AfxMessageBox(_T("数据库连接失败！"));
        return false;
    }
    else {
        AfxMessageBox(_T("数据库连接成功！"));
		mysql_query(&mysqlCon, "SET NAMES GB2312");//设置字符集，防止中文乱码
		return true;
    }
}

vector<StuInfo> SQLInterface::Get_All_Info()
{
    vector<StuInfo> Info;

	snprintf(sql, SQL_MAX, "SELECT * FROM Info1");//SQL语句
    //查询数据
	int ret = mysql_real_query(&mysqlCon, sql, (unsigned long)strlen(sql));//执行SQL语句 

    //判断查询结果
    if (ret) {
        AfxMessageBox(_T("查询失败！"));
        return Info;
    }
    else {
        res = mysql_store_result(&mysqlCon); //储存结果集
    }

	//输出结果集,逐行输出
    while (row = mysql_fetch_row(res)) {
        StuInfo stuinfo = StuInfo(row[0], row[1], atoi(row[2]), stod(row[3]), stod(row[4]), stod(row[5]));
        //这里可以将stuinfo存入一个容器中，便于后续操作
		Info.push_back(stuinfo);

    }

	mysql_free_result(res); //释放结果集内存

    return Info;
}

bool SQLInterface::Add_Info(StuInfo Info)
{
	snprintf(sql, SQL_MAX, "INSERT INTO info1 VALUES('%s', '%s', %d, %lf, %lf, %lf);",
		Info.m_name.c_str(), Info.m_sex.c_str(), Info.m_class_, Info.m_score1, Info.m_score2, Info.m_score3);//SQL语句
	int ret = mysql_real_query(&mysqlCon, sql, (unsigned long)strlen(sql));//执行SQL语句
	//判断执行结果
	if (ret) {
        AfxMessageBox(_T("添加失败！"));
		return false;
	}
    return true;
}

bool SQLInterface::Del_Info(StuInfo Info)
{
    snprintf(sql, SQL_MAX, "DELETE FROM info1 WHERE name = '%s';",Info.m_name.c_str());//SQL语句
    int ret = mysql_real_query(&mysqlCon, sql, (unsigned long)strlen(sql));//执行SQL语句
    //判断执行结果
    if (ret) {
        AfxMessageBox(_T("删除失败！"));
        return false;
    }
    return true;
}

bool SQLInterface::Update_Info(StuInfo old_Info, StuInfo new_Info)
{
    snprintf(sql, SQL_MAX, "UPDATE info1 SET name = '%s', sex = '%s', class_ = %d, score1 = %lf, score2 = %lf, score3 = %lf WHERE name = '%s';", 
        new_Info.m_name.c_str(), new_Info.m_sex.c_str(), new_Info.m_class_, new_Info.m_score1, new_Info.m_score2, new_Info.m_score3, old_Info.m_name.c_str());//SQL语句
	int ret = mysql_real_query(&mysqlCon, sql, (unsigned long)strlen(sql));//执行SQL语句
	//判断执行结果
    if (ret) {
        AfxMessageBox(_T("修改失败！"));
		return false;
    }
    return true;
}

vector<StuInfo> SQLInterface::Select_Info(CString name)
{
    vector<StuInfo> result;

    snprintf(sql, SQL_MAX, "SELECT *FROM info1 WHERE name = '%s';", name);//SQL语句
    int ret = mysql_real_query(&mysqlCon, sql, (unsigned long)strlen(sql));//执行SQL语句

    //判断查询结果
    if (ret) {
        AfxMessageBox(_T("查询失败！"));
        return result;
    }
    else {
        res = mysql_store_result(&mysqlCon); //储存结果集
    }

    //输出结果集,逐行输出
    while (row = mysql_fetch_row(res)) {
        StuInfo stuinfo = StuInfo(row[0], row[1], atoi(row[2]), stod(row[3]), stod(row[4]), stod(row[5]));
        //这里可以将stuinfo存入一个容器中，便于后续操作
        result.push_back(stuinfo);

    }

    mysql_free_result(res); //释放结果集内存

    return result;

}

void SQLInterface::Close_MySQL()
{
	mysql_close(&mysqlCon);//关闭数据库连接
}
