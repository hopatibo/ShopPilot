// AutoGenImages_ExternalImages_Sheet.cpp : Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "AutoGenImages_ExternalImages_Sheet.h"
#include "AutoGenImages_ExternalImages_Page1.h"
#include "AutoGenImages_ExternalImages_Page2.h"
#include "AutoGenImages_ExternalImages_Page3.h"

// CAutoGenImages_ExternalImages_Sheet

IMPLEMENT_DYNAMIC(CAutoGenImages_ExternalImages_Sheet, CPropertySheet)
CAutoGenImages_ExternalImages_Sheet::CAutoGenImages_ExternalImages_Sheet(UINT nIDCaption, CWnd* pParentWnd, UINT iSelectPage)
	:CPropertySheet(nIDCaption, pParentWnd, iSelectPage)
{
}

CAutoGenImages_ExternalImages_Sheet::CAutoGenImages_ExternalImages_Sheet(LPCTSTR pszCaption, CWnd* pParentWnd, UINT iSelectPage)
	:CPropertySheet(pszCaption, pParentWnd, iSelectPage)
{
	m_pPage1 = new CAutoGenImages_ExternalImages_Page1();
	m_pPage2 = new CAutoGenImages_ExternalImages_Page2();
	m_pPage3 = new CAutoGenImages_ExternalImages_Page3();

	this->AddPage(m_pPage1);
	this->AddPage(m_pPage2);
	this->AddPage(m_pPage3);

	this->SetWizardMode();

	m_pPage1->m_pSheet = this;
	m_pPage2->m_pSheet = this;
	m_pPage3->m_pSheet = this;
	
	this->m_psh.dwFlags |= PSH_NOAPPLYNOW;
}

CAutoGenImages_ExternalImages_Sheet::~CAutoGenImages_ExternalImages_Sheet()
{
	delete m_pPage1;
	delete m_pPage2;
	delete m_pPage3;
}

BEGIN_MESSAGE_MAP(CAutoGenImages_ExternalImages_Sheet, CPropertySheet)
END_MESSAGE_MAP()


BOOL CAutoGenImages_ExternalImages_Sheet::GetThreadParameters(CAutoGenImages_ThreadParams* paramsOut) {
	if (!m_pPage1->m_hWnd || !m_pPage2->m_hWnd || !m_pPage3->m_hWnd) {
		throw CString("Es wurden noch nicht alle nötigen Einstellungen eingetragen.");
	}

	paramsOut->pCtrlLog						= &m_pPage3->m_ctrlLog;
	paramsOut->pCtrlProgress				= &m_pPage3->m_ctrlProcess;
	paramsOut->pExternalCancelFlag			= m_pPage3->m_pCancelThread;
	paramsOut->hwndParent					= m_pPage3->GetSafeHwnd();
	
	// Eingabe
	paramsOut->strInputSourceDir			= m_pPage1->m_strSourceDir;
	paramsOut->strInputFilterRegex			= (m_pPage1->m_nSelectedFilter == 1 ? m_pPage1->m_strRegex : _T("\\.{jpe?g}|{gif}|{png}$"));
	paramsOut->bInputRecursive				= m_pPage1->m_bRecursive;
	
	// Verarbeitung
	paramsOut->bScaleBranding				= m_pPage2->m_bBranding;
	paramsOut->strBrandingFile				= m_pPage2->m_strBrandingFile;
	paramsOut->nScaleBrandingTransparency	= m_pPage2->m_nBrandingTransparency;
	paramsOut->nScaleBrandingPosition		= (CUtilImage::Position) m_pPage2->m_ctrlBrandingPosition.GetCurSel();
	paramsOut->nScaleWidth					= m_pPage2->m_nWidth;
	paramsOut->nScaleHeight					= m_pPage2->m_nHeight;
	paramsOut->crBgColor					= m_pPage2->m_nBgColor;
	
	// Ausgabe
	paramsOut->strOutputTargetDir			= m_pPage1->m_strTargetDir;
	paramsOut->bOutputCreateSubdirs			= (m_pPage1->m_nSelectedRecOption == 1);
	paramsOut->strOutputFormat				= m_pPage2->m_strOutputFormat;
	if (paramsOut->strOutputFormat.Find("(") > -1) { // (original beibehalten) 
		paramsOut->strOutputFormat = "";
	}

	// Prüfen, ob alle nötigen Daten korrekt eingetragen wurden
	return TRUE;
}
