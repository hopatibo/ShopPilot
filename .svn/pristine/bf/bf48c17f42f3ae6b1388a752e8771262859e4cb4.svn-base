#pragma once
#include "afx.h"
class CShop;
class CHaendlerDataList;
class CStaticBuilder :
	public CObject
{
public:
	CStaticBuilder(CShop* pShop);
	~CStaticBuilder(void);

	BOOL SetupStatDir();
	BOOL CheckVerzeichnis(); 
	CString DoCmd();
	CString StartSB();
	int StartSBMD(CStringList &urls, CHaendlerDataList *pOutHaendler = NULL, BOOL bAllUrls = FALSE);

	// Selektoren
	CString	getFolder();
	void	setFolder(CString strFolder);
	BOOL	getAuto();
	void	setAuto(BOOL bAuto);
	BOOL	getLinkliste();
	void	setLinkliste(BOOL bLinkliste);
	long	getIndexSeitenNr();
	void	setIndexSeitenNr(long lSeitennr);
	BOOL	getAutoindex2();
	void	setAutoindex2(BOOL bAutoindex2);
	CString	getIndexFolder();
	void	setIndexFolder(CString strIndexFolder);
	int		getMaxLength();
	void	setMaxLength(int iLength);
	CString	getSeparator();	
	void	setSeparator(CString strSeparator);
	void	setNoDetailPages(BOOL bNoDetailPages);
	BOOL	getNoDetailPages();

	int		getMDSelectedMerch() { return m_nMDSelectedMerch; }
	void	setMDSelectedMerch(int nMerchID) { m_nMDSelectedMerch = nMerchID; }
	BOOL	getLinkStartPage2HTMLRoot() { return m_bLinkStartPage2HTMLRoot; }
	void	setLinkStartPage2HTMLRoot(BOOL flag) { m_bLinkStartPage2HTMLRoot = flag; }

	int		getDeleteTime() { return m_delete_time; }
	void	setDeleteTime(int t) {m_delete_time = t; }

	BOOL	getSplitLinkList() { return m_bSplitLinkList; }
	void	setSplitLinkList(BOOL split) { m_bSplitLinkList = split; }

	int		getSplitLinkListVal() {return m_iSplitLinkListVal; }
	void	setSplitLinkListVal(int val) { m_iSplitLinkListVal = val; }

	CString	getSplitLinkListVal_string() {return m_sSplitLinkListVal; }
	void	setSplitLinkListVal_string(CString val) { m_sSplitLinkListVal = val; }

	BOOL	getFileNameOpt() { return m_sFilenameOpt; }
	void	setFileNameOpt(BOOL opt) { m_sFilenameOpt = opt; }

	BOOL	getUniqeDetail() { return m_buniqueDetail; }
	void	setUniqeDetail(BOOL opt) { m_buniqueDetail = opt; }

	BOOL	getMaxDetail() { return m_bmaxDetail; }
	void	setMaxDetail(BOOL opt) { m_bmaxDetail = opt; }

	BOOL	getUseModRewrite() { return m_bUseModRewrite; }
	void	setUseModRewrite(BOOL opt) { m_bUseModRewrite = opt; }

	BOOL	getCatNamesInDeeplinks() { return m_bCatNamesInDeeplinks; }
	void	setCatNamesInDeeplinks(BOOL opt) { m_bCatNamesInDeeplinks = opt; }

	int		getConvertNotToLC() { return m_convert_not_to_lc; }
	void	setConvertNotToLC(int t) {m_convert_not_to_lc = t; }
	CString	getConvertToLC() { if (m_convert_not_to_lc > 0) {return (CString) "0";} else {return (CString) "1";}}

	BOOL    getHauptka_artikel() { if (m_hauptka_artikel.GetLength() > 0) return true;	else return false;}
	void    setHauptka_artikel(BOOL val) { if (val) m_hauptka_artikel= "1"; else m_hauptka_artikel= ""; } 

	BOOL    getKatpfad_seiten() {if (m_katpfad_seiten.GetLength() > 0) return true; else return false; }
	void    setKatpfad_seiten (BOOL val) { if (val) m_katpfad_seiten= "1"; else m_katpfad_seiten= ""; } 

	CShop*	getShop() { return m_pShop; }

protected:
	// Static Builder
    CString m_strFolder;
	BOOL    m_bAuto;
    BOOL    m_bLinkliste;
    long    m_lIndex_seiten_nr;
    BOOL    m_bAutoindex2;
    CString m_strIndex_folder;
	BOOL	m_bNoDetailPages;

	int		m_iMaxLength;
	CString	m_strSeparator;

	int		m_nMDSelectedMerch; // -1: Alle, 0: Std, Sonst: HID
	BOOL	m_bLinkStartPage2HTMLRoot;
	
	int		m_delete_time; // Zeit in Sekunden nach der alte Dateien gelöscht werden sollen
						   // 0 = kein löschen

	BOOL	m_bSplitLinkList;
	int		m_iSplitLinkListVal;
	CString m_sSplitLinkListVal;

	BOOL	m_sFilenameOpt;

	BOOL	m_buniqueDetail;
	BOOL	m_bmaxDetail;

	BOOL	m_bUseModRewrite;			// Neue Methode nutzen (Mod-Rewrite + Ibostatic.pm)
	BOOL	m_bCatNamesInDeeplinks;		// Name der Übergeordneten Kategorien für Detailseiten ausgeben?

	CString  m_hauptka_artikel;
	CString  m_katpfad_seiten;

	int		m_convert_not_to_lc;
	int		m_iReserve2;

	CShop* m_pShop;
public:
	virtual void Serialize(CArchive& ar);
};
