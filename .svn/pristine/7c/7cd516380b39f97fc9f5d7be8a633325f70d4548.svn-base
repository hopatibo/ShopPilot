// Util.h: Schnittstelle für die Klasse CUtil.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_UTIL_H__C38B71E2_2C4F_11D2_AF41_444553540000__INCLUDED_)
#define AFX_UTIL_H__C38B71E2_2C4F_11D2_AF41_444553540000__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000


void AFXAPI DDX_Preisangabe(CDataExchange* pDX, int nIDC, CString &str);
void AFXAPI DDX_ArtikelID(CDataExchange* pDX, int nIDC, CString &str);
void AFXAPI DDX_UserID(CDataExchange* pDX, int nIDC, CString &str);
void AFXAPI DDX_Login(CDataExchange* pDX, int nIDC, CString &str);

#include "DBDef.h"

class CIstoolDoc;
class CFrame;

// für Copydir
#define OVERWRITE_YES		1
#define OVERWRITE_ALL		2
#define OVERWRITE_NONE		4
#define OVERWRITE_NO		8

#define TAGFILES_YES       16 // den Dateien wird ein Tag vorangestellt

struct ThreadMakeBackupData {
	char		strPathname[MAX_PATH];
	char		strBackupDir[MAX_PATH];
	char		strBackupSubdir[MAX_PATH];
	int			nMaxBackups;
	BOOL		bOnSave;
};

class CUtil  
{
public:
	static int ExecuteCallback(CString strCallbackName);
	static int split(CString strSeparator, CString strTextToSplit, CStringArray* pOut);
	static CString join(CString strSeparator, CStringArray* pIn);
	static void dbgDumpArray(CStringArray* pArr);
	static CString GetHTMLBrowser();
	// zB c:\dokumente und einstellungen\ahe\temp
	static CString GetSystemTempDir();
	static int CopyDirRecursive(CString source, CString dest, CString root, BOOL bCopyAll, BOOL* bAskOverwrite, int* overwritemode);
	static BOOL CheckFileExtension(CString strPathname, CString strExtension /*ohne .*/);
	static BOOL GetFile(const CString src,CString dest);
	static CString xGetFile(CString filename, CString VorlagenVerz);
	static int xGetFile(CStringList* pListIn, CStringList* pListOut, CString VorlagenVerz);
	static CString GetDir(CString Path);
	static CTime GetModiTime();
	static BOOL CUtil::SaveFile(CString filename, CString &Content, CString dir);

	static BOOL IsLicenseValid(CString domain,CString  skey);
	static BOOL IsLicenseRangeValid(CString domain,CString  skey, int itemcount);
	static CString LicenseTyp(CString domain,CString  skey);
	static int LicenseGetSubCats(CString domain, CString skey);
	static int LicenseGetHaendler(CString domain, CString skey);
	static BOOL Decode(CString dom,CString skey); 
	static void ShowInvalidLicense(CString strErrorCode);
	static int GetOldLicenseKey(CString dom,CString skey);
	static BOOL LicenseGetOptionb(CString domain,CString skey);
	static BOOL LicenseGetStaticBuilder(CString domain,CString skey);
	static BOOL LicenseGetESD(CString domain,CString skey);
	static BOOL LicenseGetCDEnabler(CString domain,CString skey);
	static BOOL LicenseGetMultiDomain(CString domain,CString skey);
	static BOOL LicenseGetOL2(CString domain,CString skey);
	static BOOL LicenseGetOL2x(CString domain,CString skey);
	static BOOL IsStaticBuilderMDRegistered();
	static BOOL IsStaticBuilderRegistered();
	static int DoesProjectNotMatchLicense(CString dom,CString skey);

	static CString FromHTML(CString buf);
	static CString HTMLEntities2Latin1(CString buf);
	static CString Utf82Ansi(CString buf);
	static BOOL m_isdecode;

	static CString MakeValidItemId(CString idtext);

	static CString GetProgDir();
	static BOOL WindowPosStore(CWnd* pWnd, CString strUniqueWindowName);
	static BOOL WindowPosRestore(CWnd* pWnd, CString strUniqueWindowName);

	static CString file_dialog_last_img_dir;
	static CString file_dialog_last_html_dir;

private:
	static BOOL m_ol2x; 
	static BOOL m_ol2;
	static BOOL m_esd;
	static BOOL m_go;
	static BOOL m_optionb;
	static BOOL m_optionc;
	static BOOL m_enterprise;
	static BOOL m_md;
	static int m_anzartikel;
	static int m_anzsubkataloge;
	static int m_anzhaendler;
	static int m_gueltigkeitsdauer;	
	static int m_lizenzdatum;
	static int m_old_licensekey;
	static void CopyFileAndTag(CString s,CString d);

public:
	static BOOL EditFile(CString strFilename, CString workDir = "", BOOL bOpenAllTypes = TRUE);
	static BOOL StartProgram(CString progPath, CString workDir = "", CString params = "", BOOL wait = FALSE, BOOL bSlashesToBackslashes = FALSE);
	static BOOL StartProgramAndGetSTDOUT(CString progPath, CString &STDOUTBuffer_out, CString workDir = "", CString params = "", BOOL bSlashesToBackslashes = FALSE);
	CUtil();
	virtual ~CUtil();
	static void HTMLConv(CString s,CString &r);
	static CString HTMLConvDB(CString s);
	static CString CUtil::HTMLConvDBnoCR(CString s);
	static void ReplaceFirst(CString &s, CString Key, CString Replmnt);
	static void ReplaceFirst2(CString &s, CString Key, CString Replmnt);
	static void ReplaceFirst(CString &s, CString Key, int i);
	static void RemoveIdent(CString &s);
	static void ReplaceFirst(CString &s, CString Key, double d);
	static void ReplaceDecimal(CString &s, CString Key,double d);
	static void CUtil::ReplaceDecimal(CString &s, CString Key,COleCurrency d);
	static void CUtil::ReplaceFirstQuote(CString &s, CString Key, CString Replmnt);
	static CString CUtil::QuoteExport(CString s);
	static CString CUtil::URLEncode(CString &sIn);
	static CString CUtil::URLEncodeNoWhitespaces(CString sIn);


	static CString DecTrenner;
	static CString FormatMoney(CString s,CIstoolDoc *doc);
	static CString LocaleNumber(CString s);	
	static CString GetConnectUserId(CString c,int type);  
	static CString GetConnectPwd(CString c,int type);  
	static CString GetConnectMdbFile(CString c,int type);  
	static CString GetConnectDriver(CString c,int type);  
	static CString GetConnectDB(CString c,BOOL remote);  
	static CString GetDSN(CString c);  
	static CString BuildGatewayAccessDSN(CString driver,CString mdbfile);
	static CString BuildGatewayMysqlDSN(CString dbname,CString dbuser,CString dbpassword);
	static int IsGatewayConnect(CString c);
	static int IsDriverConnect(CString c);
	static int PostSQL(CString c,CString *sql, CString *errstr);
	static CString cr_filter(CString s);  
    static CString GetToken(CString &s, CString DEL, int &pos);
	static BOOL IsAscii(CString &s);
	static BOOL FileExists(CString &s);
	static BOOL DirExists(CString &s,BOOL msg=TRUE);
	static CString xdecrypt(CString l, int key); 

	static CString i2s(int i);
	static CString f2s(float f);
	static CString c2s(COleCurrency c);
	static int s2cent(CString s);
	static COleCurrency cents2c(CString s);
	static CString	c2cents(COleCurrency c);
	static CString d2s(CTime d);
	static CString ConvDB(CString s);
	static void HTMLConvDB(CString s, CString &r);
	static CString UTF8toANSI(CString str);

	static PROCESS_INFORMATION* StartLiveView(CString root,CString cgi,CString cat,CString port);
	static bool StopLiveView(PROCESS_INFORMATION** pp_liveviewpi);
	static PROCESS_INFORMATION* RestartLiveView(PROCESS_INFORMATION** pp_liveviewpi);

	static CString GetTablePrefix(CIstoolDoc *pd, BOOL bForcePrefixEnabled=FALSE); 
	// bForcePrefixEnabled: falls zwar so noch nicht gespeichert aber trotzdem ein Prefix zurückgegeben werden soll

	static	CString GetHTMLApplication();

	static CFrame* CUtil::GetFrame(int type);

	static BOOL HasAccessToCmd(int id);

	static BOOL OpenImportDatabase(CDBDef &database, CString &ConnectStr);
	static void GetThreadMakeBackupData(ThreadMakeBackupData* pOut, BOOL bSaving = FALSE);
	static CString ReplaceDBPWD(CString connectstr, char replace = '*');

	static CString ProcessFileException(CFileException* pFE = NULL);
	static BOOL GetLastError_AsString(DWORD& dwErrorCodeOut, CString& strMsgOut);

	static BOOL IsNewerFile(CString filenameToTest, CString filenameCompareWith);
	static CString EncryptUserPassword(CString strPlainTextPW);

	static void Sort(CStringArray &arr, bool bCaseSensitive = false, bool bAscending = true);
	static int GetBackups(CStringArray& arrOut);

	static int CALLBACK listctrl_compare_alphabetic(LPARAM lParam1, LPARAM lParam2, LPARAM lParamSort)
	{
		CListCtrl* pListCtrl = (CListCtrl*) lParamSort;
		CString    strItem1 = pListCtrl->GetItemText(static_cast<int>(lParam1), 0);
		CString    strItem2 = pListCtrl->GetItemText(static_cast<int>(lParam2), 0);

		return strItem1.CompareNoCase(strItem2);
	} 

	static int CALLBACK listctrl_compare_alphabetic_col1(LPARAM lParam1, LPARAM lParam2, LPARAM lParamSort)
	{
		CListCtrl* pListCtrl = (CListCtrl*) lParamSort;
		CString    strItem1 = pListCtrl->GetItemText(static_cast<int>(lParam1), 1);
		CString    strItem2 = pListCtrl->GetItemText(static_cast<int>(lParam2), 1);

		return strItem1.CompareNoCase(strItem2);
	} 
	static CMap<int,int,CString,CString> TRANStoENTITY;
};


class CUtilHttp {
public:
	CUtilHttp(int nMethod);
	~CUtilHttp();
	int DoRequest(CString URL, CString *postdata);
	CString GetResult();
private:
	CString result;
	CInternetSession* psession;
	CHttpConnection* pServer;
	CHttpFile* pFile;
	
	int Method;

	DWORD dwHttpRequestFlags;

	CString Headers;
};

#endif // !defined(AFX_UTIL_H__C38B71E2_2C4F_11D2_AF41_444553540000__INCLUDED_)
