#include "../XEngine_Hdr.h"

bool HTTPTask_TaskPost_Plugin(LPCXSTR lpszClientAddr, LPCXSTR lpszMsgBuffer, int nMsgLen)
{
	int nSDLen = 0;
	XCHAR tszSDBuffer[10240] = {};
	list<XENGINE_PLUGININFO> stl_ListPluginInfo;

	int nListCount = 0;
	XCHAR** pptszListFile;
	PluginExtension_Loader_List(&pptszListFile, &nListCount);
	for (int i = 0; i < nListCount; i++)
	{
		XENGINE_PLUGININFO st_PluginInfo = {};
		if (!PluginExtension_Loader_GetForModule(pptszListFile[i], st_PluginInfo.tszPluginFile, st_PluginInfo.tszPluginName, st_PluginInfo.tszPluginVer, st_PluginInfo.tszPluginAuthor, st_PluginInfo.tszPluginDesc))
		{
			XLOG_PRINT(xhLog, XENGINE_HELPCOMPONENTS_XLOG_IN_LOGLEVEL_ERROR, _X("HTTP客户端:%s,请求获取插件信息失败,错误码:%lX"), lpszClientAddr, PluginExtension_GetLastError());
			continue;
		}
		stl_ListPluginInfo.push_back(st_PluginInfo);
	}
	ModuleProtocol_Packet_Plugin(tszSDBuffer, &nSDLen, &stl_ListPluginInfo);
	XEngine_Network_Send(lpszClientAddr, tszSDBuffer, nSDLen);
	XLOG_PRINT(xhLog, XENGINE_HELPCOMPONENTS_XLOG_IN_LOGLEVEL_INFO, _X("HTTP客户端:%s,请求查询插件成功,插件个数:%d"), lpszClientAddr, stl_ListPluginInfo.size());
	return true;
}