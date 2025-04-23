#pragma once

class CAutoGenImages_ExternalImages_Page1;
class CAutoGenImages_ExternalImages_Page2;
class CAutoGenImages_ExternalImages_Page3;

// CAutoGenImages_ExternalImages_Sheet

#include "utilimage.h"
class CAutoGenImages_ThreadParams {
public:
	// Eigenschaften für den Thread
	CRichEditCtrl*			pCtrlLog;				// Log-Ausgabe
	CProgressCtrl*			pCtrlProgress;			// Fortschrittsanzeige
	BOOL*					pExternalCancelFlag;	// Falls TRUE wird der Thread beendet
	HWND					hwndParent;				// Für Notifications (MY_NOTIFY_THREAD_ENDED)

	// Eingabe
	CString					strInputSourceDir;
	CString					strInputFilterRegex;
	BOOL					bInputRecursive;
	
	// Verarbeitung
	BOOL					bScaleBranding;
	CString					strBrandingFile;
	int						nScaleBrandingTransparency;
	CUtilImage::Position	nScaleBrandingPosition;
	int						nScaleWidth;
	int						nScaleHeight;
	COLORREF				crBgColor;
	
	// Ausgabe
	CString					strOutputTargetDir;
	BOOL					bOutputCreateSubdirs;
	CString					strOutputFormat;
};

class CAutoGenImages_ExternalImages_Sheet : public CPropertySheet
{
	DECLARE_DYNAMIC(CAutoGenImages_ExternalImages_Sheet)

public:
	CAutoGenImages_ExternalImages_Sheet(UINT nIDCaption, CWnd* pParentWnd = NULL, UINT iSelectPage = 0);
	CAutoGenImages_ExternalImages_Sheet(LPCTSTR pszCaption, CWnd* pParentWnd = NULL, UINT iSelectPage = 0);
	virtual ~CAutoGenImages_ExternalImages_Sheet();

protected:
	
	DECLARE_MESSAGE_MAP()

public: 
	CAutoGenImages_ExternalImages_Page1* m_pPage1;
	CAutoGenImages_ExternalImages_Page2* m_pPage2;
	CAutoGenImages_ExternalImages_Page3* m_pPage3;

	BOOL GetThreadParameters(CAutoGenImages_ThreadParams* paramsOut);
};


