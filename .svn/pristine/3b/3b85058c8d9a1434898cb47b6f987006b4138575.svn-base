// AutoGenImages_ExternalImages_Page3.cpp : Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "util.h"
#include "AutoGenImages_ExternalImages_Page1.h"
#include "AutoGenImages_ExternalImages_Page2.h"
#include "AutoGenImages_ExternalImages_Sheet.h"
#include ".\autogenimages_externalimages_page3.h"
#include "regex.h"

#define MY_NOTIFY_THREAD_ENDED WM_USER + 1


// CAutoGenImages_ExternalImages_Page3-Dialogfeld

IMPLEMENT_DYNAMIC(CAutoGenImages_ExternalImages_Page3, CPropertyPage)
CAutoGenImages_ExternalImages_Page3::CAutoGenImages_ExternalImages_Page3()
	: CPropertyPage(CAutoGenImages_ExternalImages_Page3::IDD)
{
	m_pSheet = NULL;
	m_pThreadProcess = NULL;
	m_pCancelThread = new BOOL;
	*m_pCancelThread = FALSE;
}

CAutoGenImages_ExternalImages_Page3::~CAutoGenImages_ExternalImages_Page3()
{
}

void CAutoGenImages_ExternalImages_Page3::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LOG, m_ctrlLog);
	DDX_Control(pDX, IDC_PROGRESS, m_ctrlProcess);
}


BEGIN_MESSAGE_MAP(CAutoGenImages_ExternalImages_Page3, CPropertyPage)
	ON_BN_CLICKED(IDC_BTN_START_PROCESSING, OnBnClickedBtnStartProcessing)
END_MESSAGE_MAP()


// CAutoGenImages_ExternalImages_Page3-Meldungshandler
#include "fileoverwritebox.h"
UINT processFilesFunc(LPVOID pParams) {
	/*DWORD* params = (DWORD*)(pParams);
	CRichEditCtrl* pCtrlLog			= (CRichEditCtrl*)params[0];
	CProgressCtrl* pCtrlProgress	= (CProgressCtrl*)params[1];
	BOOL* pExternalCancelFlag		= (BOOL*)params[2];
	HWND hwndPropertyPage			= (HWND)params[3];*/

	CAutoGenImages_ThreadParams* params = (CAutoGenImages_ThreadParams*)pParams;

	TRACE("thread processFilesFunc: started\n");

	

	HWND hwndBtn = ::GetDlgItem(params->hwndParent, IDC_BTN_START_PROCESSING);
	::EnableWindow(hwndBtn, TRUE);



	CStringArray arrImgFiles;

	CRegex::FindFiles(
		params->strInputSourceDir, 
		params->strInputFilterRegex,
		params->bInputRecursive, 
		&arrImgFiles
	);

	params->pCtrlProgress->SetRange(0, (short)arrImgFiles.GetCount());

	CString strSourceDir = params->strInputSourceDir + "\\";
	CString strTargetDir = params->strOutputTargetDir + "\\";
	int nSourceDirLength = strSourceDir.GetLength();

	CHARFORMAT2 cf;
	params->pCtrlLog->GetDefaultCharFormat(cf);
	cf.dwMask |= CFM_FACE;
	strcpy_s(cf.szFaceName, _T("Courier New"));
	params->pCtrlLog->SetDefaultCharFormat(cf);
	
	int nOK = 0;
	int nERR = 0;
	int nWARN = 0;
	
	BOOL bAskOverwrite = TRUE; // Beim ersten Mal nachfragen
	int overwritemode = 0;	   // Hier wird die Auswahl gespeichert (Alle / Keine überschreiben)

	params->pCtrlLog->SetSel(0, -1);
	params->pCtrlLog->ReplaceSel("Starte Bildverarbeitung für externe Dateien\r\n\r\n");
	params->pCtrlLog->LineScroll(3, 0);

	TRACE("thread processFilesFunc: starting loop...\n");

	for (int i = 0; i < arrImgFiles.GetCount(); i++) {
		TRACE("thread processFilesFunc: loop init\n");

		if (*(params->pExternalCancelFlag)) {
			TRACE("thread processFilesFunc: cancelflag set\n");
			TRACE("thread processFilesFunc: cancel 1...\n");
			//delete params;
			// Thread soll von ausserhalb abgebrochen werden
			HWND hwndInfoLine = ::GetDlgItem(params->hwndParent, IDC_INFO_CURRENT_FILE);
			TRACE("thread processFilesFunc: cancel 2...\n");
			::SetWindowText(hwndInfoLine, _T("Bildverarbeitung abgebrochen"));
			TRACE("thread processFilesFunc: cancel 3...\n");
			TRACE("thread processFilesFunc: notify parent about cancel\n");
			SendMessage(params->hwndParent, MY_NOTIFY_THREAD_ENDED, (WPARAM)AfxGetThread(), NULL);
			AfxEndThread(0, FALSE);
			TRACE("thread processFilesFunc: cancel 4...\n");
		} else {
			TRACE("thread processFilesFunc: cancelflag not set\n");
		}

		HWND hwndInfoLine = ::GetDlgItem(params->hwndParent, IDC_INFO_CURRENT_FILE);
		::SetWindowText(hwndInfoLine, _T("Verarbeite: " + arrImgFiles[i]));
		CString strCurFile_rel = arrImgFiles[i];
		strCurFile_rel.Delete(0, nSourceDirLength);

		/*CParsedFilepath fp;
		CUtilImage::parseFilepath(strTargetDir + strCurFile_rel, pISTOOLDOC->m_shop.m_Catalog, fp);
		USES_CONVERSION;
		LPCWSTR p = T2W(fp.strPathtofile);
		SHCreateDirectory(NULL, p);
		if (stat != ERROR_SUCCESS) {
			int j = 0;
		}*/

		CString strCurFile_rel_in = strCurFile_rel;
		CString strCurFile_rel_out = strCurFile_rel;

		if (params->strOutputFormat.GetLength()) {
			int n = strCurFile_rel_out.ReverseFind('.');
			strCurFile_rel_out.Delete(n, strCurFile_rel_out.GetLength() - n);
			strCurFile_rel_out += "." + params->strOutputFormat;
		}

		if (!params->bOutputCreateSubdirs) {
			strCurFile_rel_out.Delete(0, strCurFile_rel_out.ReverseFind('\\')+1);
		}

		// Prüfen, ob Datei schon vorhanden ist
		BOOL bCopy = TRUE;
		{
			CFileFind fftemp;
			if (fftemp.FindFile(strTargetDir + strCurFile_rel_out)) 
			{
				bCopy = FALSE;
				if (bAskOverwrite && !(
					(overwritemode & OVERWRITE_ALL) || (overwritemode & OVERWRITE_NONE))) 
				{
					CFileOverwriteBox box("Datei überschreiben?", "Datei überschreiben?", strTargetDir + strCurFile_rel_out, &overwritemode);
					box.DoModal(); // verändert OVERWRITE
				}
                if ((overwritemode & OVERWRITE_ALL) || (overwritemode & OVERWRITE_YES)) 
					bCopy = TRUE;
				else
					bCopy = FALSE;
			}	
		}
		
		TRACE("thread processFilesFunc: start copy %d\n", bCopy);
		if (bCopy) {
			CStringList errors;
			CUtilImage::ScaleResult res = CUtilImage::ScaleResult::resNone;
			if (params->bScaleBranding) {
				res = CUtilImage::copyResized(
					strSourceDir + strCurFile_rel_in, 
					strTargetDir + strCurFile_rel_out, 
					params->nScaleWidth,
					params->nScaleHeight,
					pISTOOLDOC,
					&errors,
					params->strBrandingFile,
					params->nScaleBrandingTransparency,
					params->nScaleBrandingPosition,
					params->crBgColor
				);
			} else {
				res = CUtilImage::copyResized(
					strSourceDir + strCurFile_rel_in, 
					strTargetDir + strCurFile_rel_out, 
					params->nScaleWidth,
					params->nScaleHeight,
					pISTOOLDOC,
					&errors,
					"",
					0,
					CUtilImage::Position::middlecenter,
					params->crBgColor
				);
			}
		

			// TODO Branding

			if ((res == CUtilImage::ScaleResult::resError) ||
				(res == CUtilImage::ScaleResult::resWarning)) 
			{
				CString line =	"Quell-Datei:    " + strSourceDir + strCurFile_rel + "\r\n";
				line +=			"Ausgabe-Datei:  " + strTargetDir + strCurFile_rel_out + "\r\n";
				POSITION pos = errors.GetHeadPosition();
				while (pos) {
					if (res == CUtilImage::ScaleResult::resError) {
						line += "Fehler: ";
					} else {
						line += "Warnung: ";
					}
					line += errors.GetAt(pos) + "\r\n";
					errors.GetNext(pos);
				}
				line += "\r\n";

				params->pCtrlLog->SetSel(-1, -1);
				params->pCtrlLog->ReplaceSel(line);
				params->pCtrlLog->LineScroll(3 + errors.GetCount(), 0);
				if (res == CUtilImage::ScaleResult::resError) {
					nERR++;
				} else {
					nWARN++;
				}
			} else {
				nOK++;
			}
		}
		TRACE("thread processFilesFunc: copy done\n");
		
		params->pCtrlProgress->SetPos(i+1);

		TRACE("thread processFilesFunc: position updated...\n");
	}

	{
		TRACE("thread processFilesFunc: print info...\n");
		CString status = "";
		status.Format("\r\nBildverarbeitung beendet\r\n%20s: %5d\r\n%20s: %5d (%d %s)\r\n%20s: %5d\r\n", 
			"Verarbeitete Dateien", nOK+nERR,
			"davon erfolgreich", nOK, nWARN, "Warnungen",
			"davon fehlerhaft", nERR
		);
		params->pCtrlLog->SetSel(-1, -1);
		params->pCtrlLog->ReplaceSel(status);
		params->pCtrlLog->LineScroll(6, 0);

		HWND hwndInfoLine = ::GetDlgItem(params->hwndParent, IDC_INFO_CURRENT_FILE);
		::SetWindowText(hwndInfoLine, _T("Bildverarbeitung abgeschlossen"));
	}

	//TRACE("thread processFilesFunc: terminating...");

	// Aufrufendes Fenster benachrichtigen und auf Antwort warten
	TRACE("thread processFilesFunc: notify parent about termination\n");
	SendMessage(params->hwndParent, MY_NOTIFY_THREAD_ENDED, (WPARAM)AfxGetThread(), NULL);
	//delete params;
	return 0;
}

void CAutoGenImages_ExternalImages_Page3::OnBnClickedBtnStartProcessing()
{
	CWnd* pBtn = GetDlgItem(IDC_BTN_START_PROCESSING);
	pBtn->EnableWindow(FALSE);
	m_pSheet->GetDlgItem(IDCANCEL)->EnableWindow(FALSE);

	if (!m_pThreadProcess) {
		*m_pCancelThread = FALSE;

		CAutoGenImages_ThreadParams *params = new CAutoGenImages_ThreadParams;
		try {
			m_pSheet->GetThreadParameters(params);
			m_pSheet->SetWizardButtons(0);
			
			pBtn->SetWindowText("Bildverarbeitung abbrechen");
			m_pThreadProcess = AfxBeginThread(processFilesFunc, (LPVOID)params, THREAD_PRIORITY_NORMAL, 0, CREATE_SUSPENDED, NULL);
			m_pThreadProcess->m_bAutoDelete = FALSE;
			m_pThreadProcess->ResumeThread();
			Sleep(1000);
		} catch (CString err) {
			AfxMessageBox(err);
		}
	} else {
		if (CancelThread()) {
			m_pThreadProcess = NULL;
			m_pSheet->SetWizardButtons(PSWIZB_BACK);
			m_pSheet->GetDlgItem(IDCANCEL)->EnableWindow(TRUE);
			pBtn->SetWindowText("Bildverarbeitung ausführen");
		}
		pBtn->EnableWindow(TRUE);
	}
}

BOOL CAutoGenImages_ExternalImages_Page3::OnInitDialog()
{
	CPropertyPage::OnInitDialog();

	return TRUE;  // return TRUE unless you set the focus to a control
	// AUSNAHME: OCX-Eigenschaftenseite muss FALSE zurückgeben.
}

BOOL CAutoGenImages_ExternalImages_Page3::OnSetActive()
{
	m_pSheet->SetWizardButtons(PSWIZB_BACK);
	m_pSheet->GetDlgItem(IDCANCEL)->ShowWindow(SW_SHOW);
	m_pSheet->GetDlgItem(IDCANCEL)->EnableWindow(TRUE);
	m_pSheet->GetDlgItem(IDCANCEL)->SetWindowText(_T("Schliessen"));

	return CPropertyPage::OnSetActive();
}

BOOL CAutoGenImages_ExternalImages_Page3::CancelThread() {
	TRACE("CancelThread Called\n");

	if (m_pThreadProcess) {

		// Thread bei Anzeige der MessageBox anhalten, 
		// damit m_pThreadProcess nicht zwischenzeitlich ungültig werden kann.
		DWORD dwStatus = m_pThreadProcess->SuspendThread();
		TRACE("CancelThread SuspendThread=%d\n", dwStatus);

		int nRes = AfxMessageBox("Möchten Sie die Bildverarbeitung abbrechen?", MB_YESNO);
		
		if (nRes == IDNO) {
			dwStatus = m_pThreadProcess->ResumeThread();
			TRACE("CancelThread ResumeThread=%d and return\n", dwStatus);
			return FALSE;
		} else {
			CWaitCursor w;
			DWORD dwCode = 0;

			TRACE("CancelThread ResumeThread and wait for response\n");

			*m_pCancelThread = TRUE;

			// HANDLE holen und danach fortsetzen
			HANDLE hThread = m_pThreadProcess->m_hThread;
			dwStatus = m_pThreadProcess->ResumeThread();

			return FALSE;
			TRACE("CancelThread ResumeThread=%d, hThread=%p\n", dwStatus, hThread);

			// Auf Thread-Ende warten.
			TRACE("WaitForSingleObject(%p)...\n", hThread);
			DWORD res = WaitForSingleObject(hThread, 1000 * 60); // Max 1 Min warten
			TRACE("WaitForSingleObject(%p) returned %d\n", hThread, res);

			delete m_pThreadProcess;
			m_pThreadProcess = NULL;
		}
	}
	return TRUE;
}

BOOL CAutoGenImages_ExternalImages_Page3::OnQueryCancel()
{
	if (!CancelThread()) {
		return FALSE;
	}

	return CPropertyPage::OnQueryCancel();
}


BOOL CAutoGenImages_ExternalImages_Page3::OnWndMsg(UINT message, WPARAM wParam, LPARAM lParam, LRESULT* pResult)
{
	if (m_pThreadProcess) {
		if ((message == MY_NOTIFY_THREAD_ENDED) && (wParam == (WPARAM)m_pThreadProcess)) {
			TRACE("OnWndMsg MY_NOTIFY_THREAD_ENDED - start\n");
			//delete m_pThreadProcess;
			m_pThreadProcess->m_bAutoDelete = TRUE;
			m_pThreadProcess = NULL;
			m_pSheet->SetWizardButtons(PSWIZB_BACK/* | PSWIZB_FINISH*/);
			CWnd* pBtn = GetDlgItem(IDC_BTN_START_PROCESSING);
			pBtn->SetWindowText("Bildverarbeitung ausführen");
			*m_pCancelThread = FALSE;
			TRACE("OnWndMsg MY_NOTIFY_THREAD_ENDED - end\n");
			m_pSheet->GetDlgItem(IDCANCEL)->EnableWindow(TRUE);
			return TRUE; // Korrekt verarbeitet
		}
	}

	return CPropertyPage::OnWndMsg(message, wParam, lParam, pResult);
}
