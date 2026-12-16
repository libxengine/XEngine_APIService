#include "pch.h"
#include "Plugin_Zodiac.h"
/********************************************************************
//    Created:     2022/04/21  15:50:22
//    File Name:   D:\XEngine_APIService\XEngine_Source\XEngine_PluginModule\ModulePlugin_Zodiac\Plugin_Zodiac\Plugin_Zodiac.cpp
//    File Path:   D:\XEngine_APIService\XEngine_Source\XEngine_PluginModule\ModulePlugin_Zodiac\Plugin_Zodiac
//    File Base:   Plugin_Zodiac
//    File Ext:    cpp
//    Project:     XEngine(网络通信引擎)
//    Author:      qyt
//    Purpose:     星座生肖
//    History:
*********************************************************************/
CPlugin_Zodiac::CPlugin_Zodiac()
{
	m_StrChinese[0] = _X("猴");
	m_StrChinese[1] = _X("鸡");
	m_StrChinese[2] = _X("狗");
	m_StrChinese[3] = _X("猪");
	m_StrChinese[4] = _X("鼠");
	m_StrChinese[5] = _X("牛");
	m_StrChinese[6] = _X("虎");
	m_StrChinese[7] = _X("兔");
	m_StrChinese[8] = _X("龙");
	m_StrChinese[9] = _X("蛇");
	m_StrChinese[10] = _X("马");
	m_StrChinese[11] = _X("羊");
}
CPlugin_Zodiac::~CPlugin_Zodiac()
{
}
//////////////////////////////////////////////////////////////////////////
//                       公有函数
//////////////////////////////////////////////////////////////////////////
/********************************************************************
函数名称：PluginCore_Init
函数功能：初始化插件模块
 参数.一：pSt_PluginParameter
  In/Out：In
  类型：数据结构指针
  可空：N
  意思：输入插件初始化信息
返回值
  类型：逻辑型
  意思：是否成功
备注：
*********************************************************************/
bool CPlugin_Zodiac::PluginCore_Init(XENGINE_PLUGINPARAM *pSt_PluginParameter)
{
	Zodiac_IsErrorOccur = false;

    return true;
}
/********************************************************************
函数名称：PluginCore_UnInit
函数功能：卸载插件
返回值
  类型：无
  意思：
备注：
*********************************************************************/
void CPlugin_Zodiac::PluginCore_UnInit()
{
	Zodiac_IsErrorOccur = false;
}
/********************************************************************
函数名称：PluginCore_RegisterType
函数功能：注册类型
返回值
  类型：整数型
  意思：返回注册类型
备注：
*********************************************************************/
int CPlugin_Zodiac::PluginCore_RegisterType()
{
	Zodiac_IsErrorOccur = false;
	return 0;
}
/********************************************************************
函数名称：PluginCore_GetInfo
函数功能：获取插件基础信息函数
 参数.一：ptszPluginName
  In/Out：Out
  类型：字符指针
  可空：N
  意思：处理名称
 参数.二：ptszPluginVersion
  In/Out：Out
  类型：字符指针
  可空：N
  意思：版本号.使用x.x.x.x 格式
 参数.三：ptszPluginAuthor
  In/Out：Out
  类型：字符指针
  可空：N
  意思：作者
 参数.四：ptszPluginDesc
  In/Out：Out
  类型：字符指针
  可空：N
  意思：插件描述
返回值
  类型：逻辑型
  意思：是否成功
备注：
*********************************************************************/
void CPlugin_Zodiac::PluginCore_GetInfo(XCHAR* ptszPluginName, XCHAR* ptszPluginVersion, XCHAR* ptszPluginAuthor, XCHAR* ptszPluginDesc)
{
	Zodiac_IsErrorOccur = false;

	_tcsxcpy(ptszPluginName, "zodiac");
	_tcsxcpy(ptszPluginVersion, "1.0.0.1001");
	_tcsxcpy(ptszPluginAuthor, "xengine");
	_tcsxcpy(ptszPluginDesc, "get zodiac plugin");
}
/********************************************************************
函数名称：PluginCore_Call
函数功能：调用插件
返回值
  类型：逻辑型
  意思：是否成功
备注：
*********************************************************************/
bool CPlugin_Zodiac::PluginCore_Call(XCHAR* ptszMsgBuffer, int* pInt_MsgLen, LPCXSTR lpszMsgBuffer, int nMsgLen, XCHAR*** pppInputParameters, int nInputPCount, XCHAR*** pppOutputParameters, int* pInt_OutputPCount)
{
	Zodiac_IsErrorOccur = false;

	if ((NULL == ptszMsgBuffer) || (NULL == pInt_MsgLen))
	{
		Zodiac_IsErrorOccur = true;
		Zodiac_dwErrorCode = ERROR_XENGINE_APISERVICE_PLUGIN_MODULE_ZODIAC_PARAMENT;
		return false;
	}
	XCHAR tszKeyName[128] = {};
	XCHAR tszValueName[128] = {};
	XCHAR tszChineseZodiac[64] = {};
	XCHAR tszEnglishZodiac[64] = {};
	Json::Value st_JsonRoot;
	Json::Value st_JsonObject;
	Json::StreamWriterBuilder st_JsonBuilder;

	BaseLib_String_GetKeyValue((*pppInputParameters)[1], "=", tszKeyName, tszValueName);
	Plugin_Zodiac_Chinese(tszValueName, tszChineseZodiac);
	Plugin_Zodiac_English(tszValueName, tszEnglishZodiac);

#ifdef _MSC_BUILD
	XCHAR tszUTFName1[XPATH_MIN] = {};
	XCHAR tszUTFName2[XPATH_MIN] = {};
	XCHAR tszUTFName3[XPATH_MIN] = {};
	BaseLib_Charset_AnsiToUTF(tszValueName, tszUTFName1);
	BaseLib_Charset_AnsiToUTF(tszChineseZodiac, tszUTFName2);
	BaseLib_Charset_AnsiToUTF(tszEnglishZodiac, tszUTFName3);

	st_JsonObject["tszDate"] = tszUTFName1;
	st_JsonObject["tszChineseZodiac"] = tszUTFName2;
	st_JsonObject["tszEnglishZodiac"] = tszUTFName3;
#else
	st_JsonObject["tszDate"] = tszValueName;
	st_JsonObject["tszChineseZodiac"] = tszChineseZodiac;
	st_JsonObject["tszEnglishZodiac"] = tszEnglishZodiac;
#endif
	st_JsonRoot["data"] = st_JsonObject;
	st_JsonRoot["code"] = 0;
	st_JsonRoot["msg"] = "success";
	st_JsonBuilder["emitUTF8"] = true;

	*pInt_MsgLen = Json::writeString(st_JsonBuilder, st_JsonRoot).length();
	memcpy(ptszMsgBuffer, Json::writeString(st_JsonBuilder, st_JsonRoot).c_str(), *pInt_MsgLen);
	return true;
}
//////////////////////////////////////////////////////////////////////////
//                       保护函数
//////////////////////////////////////////////////////////////////////////
bool CPlugin_Zodiac::Plugin_Zodiac_Chinese(LPCXSTR lpszDate, XCHAR* ptszCZodiac)
{
	Zodiac_IsErrorOccur = false;

	int nDate = _ttxoi(lpszDate);
	int nYear = nDate / 10000;
	nYear = nYear % 12;

	_tcsxcpy(ptszCZodiac, m_StrChinese[nYear].c_str());
	return true;
}
bool CPlugin_Zodiac::Plugin_Zodiac_English(LPCXSTR lpszDate, XCHAR* ptszEZodiac)
{
	Zodiac_IsErrorOccur = false;

	int nMonth = 0;
	int nDay = 0;
	Algorithm_String_GetMemoryInt(lpszDate, 4, 5, &nMonth);
	Algorithm_String_GetMemoryInt(lpszDate, 6, 7, &nDay);

	string m_StrEnglish[12][2] =
	{
		{ "摩羯座","水瓶座" },//一月
		{ "水瓶座","双鱼座" },//二月
		{ "双鱼座","白羊座" },//三月
		{ "白羊座","金牛座" },//四月
		{ "金牛座","双子座" },//五月
		{ "双子座","巨蟹座" },//六月
		{ "巨蟹座","狮子座" },//七月
		{ "狮子座","处女座" },//八月
		{ "处女座","天秤座" },//九月
		{ "天秤座","天蝎座" },//十月
		{ "天蝎座","射手座" },//十一月
		{ "射手座","摩羯座" },//十一月
	};
	//每个月有两个星座，数组中的值对应每个月中两个星座的分割日期
	int nConstell[]{ 20,19,21,20,21,22,23,23,23,24,23,22 };
	/*第一维输出月份，第二维由生日的日期/每个月对应的分割日期（constell_dates）,
	   为0就表示一个月中的前一个星座，否则为后一个星座，
	比如生日为5月6号，则对应输出 constells[4][0] 对应金牛座*/
	_tcsxcpy(ptszEZodiac, m_StrEnglish[nMonth - 1][nDay / nConstell[nMonth]].c_str());
	return true;
}