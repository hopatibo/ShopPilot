#pragma once

class CIstoolDoc;

#define MODUL_PAGE_RANGE	50

class CModulLib: public CObject {
public:
	static unsigned int ConvertVersionStringToNumber(CString strVersion) {
		unsigned int nVersion = 0;

		// Versionsnummern können maximal aus 3 Blöcken bestehen.
		/*
			nnn.nnn.nnn
		*/
		CStringArray tokens;
		int curPos = 0;
		CString token = strVersion.Tokenize(".", curPos);
		while (token != "") {
			tokens.Add(token);
			token = strVersion.Tokenize(".", curPos);
		}

		while (tokens.GetCount() < 3) {
			tokens.Add(0);
		}

		nVersion += atoi(tokens[0]) * 1000000;
		nVersion += atoi(tokens[1]) * 1000;
		nVersion += atoi(tokens[2]);

		return nVersion;
	}
};

class CModulRequired: public CObject {
public:
	CString m_strModulName;
	CString m_strModulVersionMin;
	unsigned int m_nVersionMin;

	CModulRequired(CString strModulName, CString strModulVersionMin = "") {
		m_strModulName = strModulName;
		m_strModulVersionMin = strModulVersionMin;
		m_nVersionMin = CModulLib::ConvertVersionStringToNumber(m_strModulVersionMin);
	}
};

class CModulInfo : public CObject
{
public:
	int module_script_version;
	CString name, version, beschreibung, datei_rel, datei_abs, seiten, outdir;
	int seiten_arr[MODUL_PAGE_RANGE];
	CStringList editablefiles;
	CStringList additionalFiles;
	CList<CModulRequired*, CModulRequired*> requiredModules;


	// Install Daten
	CString install_title;
	CString install_description;
	CStringList install_operations;
	CString install_final_description;
	
	// Uninstall Daten
	CString uninstall_title;
	CString uninstall_description;
	CStringList uninstall_operations;
	CString uninstall_final_description;
	
	CModulInfo(void) {
		for (int i=0; i<MODUL_PAGE_RANGE; i++) seiten_arr[i] = 0;
	}

	~CModulInfo() {
		while (!requiredModules.IsEmpty()) {
			delete requiredModules.RemoveHead();
		}
	}

	BOOL AddReservedPageID(int page) {
		for (int i=0; i<MODUL_PAGE_RANGE; i++) {
			if (seiten_arr[i] == 0) {
				seiten_arr[i] = page;
				return TRUE;
			}
		}
		return FALSE;
	}
};

typedef CTypedPtrList<CObList, CModulInfo*>  CModulInfoList;

class CModulUtil
{
public:
	static void GetInstalledModules(CIstoolDoc* pdoc, CModulInfoList* pOut);
	static void GetAvailableModules(CModulInfoList* pOut);
	static BOOL GetModuleInfo(CString filename, CModulInfo* pInfo);	

	static BOOL ModuleInstall(CString filename,CString target_dir,BOOL bInstall);

	static int CopyDirRecursiveSilent(CString source, CString dest, CString root, BOOL bCopyAll, 
							BOOL* bAskOverwrite, int* overwritemode, CMapStringToString* mapping);

	static CModulInfoList m_infoList;
	static CIstoolDoc* m_pdoc;
	static void ModuleInit();
	
	CModulUtil(void);
	~CModulUtil(void);
};
