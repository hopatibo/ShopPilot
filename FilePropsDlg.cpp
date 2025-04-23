// FilePropsDlg.cpp: Implementierungsdatei
//

#include "stdafx.h"
#include "istool.h"
#include "FilePropsDlg.h"
#include "filestreectrl.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// Dialogfeld CFilePropsDlg 
///////////////////////////////////////////////////////////////////////////////
// Dieser Dialog stellt einen Datei-Eigenschaftsdialog ähnlich zum Standard-
// Dialog vom Windows-Explorer zur Verfügung
///////////////////////////////////////////////////////////////////////////////

// strFilename: Datei, für welche der Dialog aufgerufen wird
CFilePropsDlg::CFilePropsDlg(CFileData* pFileData, CWnd* pParent /*=NULL*/)
	: CDialog(CFilePropsDlg::IDD, pParent)
{
	ASSERT(pFileData);
	m_pFileData = pFileData;
	//{{AFX_DATA_INIT(CFilePropsDlg)
		// HINWEIS: Der Klassen-Assistent fügt hier Elementinitialisierung ein
	//}}AFX_DATA_INIT
}


void CFilePropsDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CFilePropsDlg)
		// HINWEIS: Der Klassen-Assistent fügt hier DDX- und DDV-Aufrufe ein
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CFilePropsDlg, CDialog)
	//{{AFX_MSG_MAP(CFilePropsDlg)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Behandlungsroutinen für Nachrichten CFilePropsDlg 
#include <sys/types.h>
#include <sys/stat.h>

BOOL CFilePropsDlg::OnInitDialog() 
{
	CDialog::OnInitDialog();

	// Dateiattribute auslesen
	WIN32_FILE_ATTRIBUTE_DATA data;
	GetFileAttributesEx(m_pFileData->filePath, GetFileExInfoStandard, &data);

	DWORD dwAttribs = data.dwFileAttributes;
	SYSTEMTIME sCreate, sAccess, sWrite;
	
	// Daten aus den Dateiattributen auslesen
	FileTimeToSystemTime(&data.ftCreationTime, &sCreate);
	FileTimeToSystemTime(&data.ftLastAccessTime, &sAccess);
	FileTimeToSystemTime(&data.ftLastWriteTime, &sWrite);

	// Umwandeln der Daten in Strings der Form: wt, t.m.y, h:m:s
	CString strCreate, 
			strAccess, 
			strWrite;
	strCreate.Format("%s, %d.%d.%d, %02d:%02d:%02d", GetDayName(sCreate.wDayOfWeek),
					 sCreate.wDay, sCreate.wMonth, sCreate.wYear,
					 sCreate.wHour, sCreate.wMinute, sCreate.wSecond);
	strAccess.Format("%s, %d.%d.%d, %02d:%02d:%02d", GetDayName(sAccess.wDayOfWeek),
					 sAccess.wDay, sAccess.wMonth, sAccess.wYear,
					 sAccess.wHour, sAccess.wMinute, sAccess.wSecond);
	strWrite.Format("%s, %d.%d.%d, %02d:%02d:%02d", GetDayName(sWrite.wDayOfWeek),
					 sWrite.wDay, sWrite.wMonth, sWrite.wYear,
					 sWrite.wHour, sWrite.wMinute, sWrite.wSecond);

	// Dateiname eintragen
	GetDlgItem(IDC_EDIT_FILENAME)->SetWindowText(m_pFileData->filePath);

	// Dateigrösse berechnen... 
	struct _stat buf;
	_stat(m_pFileData->filePath, &buf);
	
	/*UINT64 uSize;
	uSize = data.nFileSizeHigh;
	Int64ShllMod32(uSize, 31);
	uSize += data.nFileSizeLow;	// UINT64 Grösse in Bytes*/
	double dSize = (double)buf.st_size;

	BOOL bMB = FALSE; // Ausgabe in MB oder KB?
	
	dSize /= 1024.;
	if (dSize > 1000.) { // Wenn mehr als 1000 KB -> Benutze MB!
		dSize /= 1024.;
		bMB = TRUE;
	}
		
	// Tausender-Punkte in die Byte Zahl einfügen 
	CString strSize;
	strSize.Format("%ld", buf.st_size);
	int tc = 0;
	for (int i = strSize.GetLength()-1; i > 0; i--) {
		tc++;
		if (tc == 3) {
			strSize.Insert(i, ".");
			tc = 0;
		}
	}
	strSize += " Bytes)";
	strSize = "(" + strSize;
	
	// Grösse in MB oder KB mit einbauen
	CString str2;
	if (bMB) 
		str2.Format("%.2f MB ", dSize);
	else 
		str2.Format("%.2f KB ", dSize);
	strSize = str2 + strSize;

	// Grösse eintragen
	GetDlgItem(IDC_STATIC_SIZE)->SetWindowText(strSize);

	// Daten
	GetDlgItem(IDC_STATIC_CREATED)->SetWindowText(strCreate);
	GetDlgItem(IDC_STATIC_TOUCH)->SetWindowText(strAccess);
	GetDlgItem(IDC_STATIC_DATE)->SetWindowText(strWrite);

	// Attribute
	if (dwAttribs & FILE_ATTRIBUTE_READONLY)
		((CButton*)GetDlgItem(IDC_CHECK_READONLY))->SetCheck(1);
	if (dwAttribs & FILE_ATTRIBUTE_ARCHIVE)
		((CButton*)GetDlgItem(IDC_CHECK_ARCHIVE))->SetCheck(1);
	if (dwAttribs & FILE_ATTRIBUTE_HIDDEN)
		((CButton*)GetDlgItem(IDC_CHECK_HIDDEN))->SetCheck(1);
	if (dwAttribs & FILE_ATTRIBUTE_SYSTEM)
		((CButton*)GetDlgItem(IDC_CHECK_SYSTEM))->SetCheck(1);
	
	// Checkboxen deaktivieren
	GetDlgItem(IDC_CHECK_READONLY)->EnableWindow(FALSE);
	GetDlgItem(IDC_CHECK_ARCHIVE)->EnableWindow(FALSE);
	GetDlgItem(IDC_CHECK_HIDDEN)->EnableWindow(FALSE);
	GetDlgItem(IDC_CHECK_SYSTEM)->EnableWindow(FALSE);
	
	CString desc;
	//0: Sonstige Files
	//1: CFileObj's
	//2: CExtFileObj's
	switch (m_pFileData->fileType) {
	case m_pFileData->FILETYPE_NONE: desc = "Diese Datei wird nicht durch ShopPilot verwendet"; break;
	case m_pFileData->FILETYPE_INT: desc = "Interne Datei, die von ShopPilot verwendet wird"; break;
	case m_pFileData->FILETYPE_EXT: desc = "Zusätzliche Datei, die von ShopPilot verwendet wird"; break;
	case m_pFileData->FILETYPE_IST: desc = "ShopPilot Projektdatei"; break;
	default: desc = "Keine Beschreibung verfügbar";
	}
	GetDlgItem(IDC_STATIC_DESC)->SetWindowText(desc);
	
	return TRUE;  
}

// iDayWeek: Wert von 0-6, der einen Wochentag darstellt. Name wird zurückgegeben.
CString CFilePropsDlg::GetDayName(int iDayOfWeek)
{
	if (iDayOfWeek == 0) return "So";
	if (iDayOfWeek == 1) return "Mo";
	if (iDayOfWeek == 2) return "Di";
	if (iDayOfWeek == 3) return "Mi";
	if (iDayOfWeek == 4) return "Do";
	if (iDayOfWeek == 5) return "Fr";
	if (iDayOfWeek == 6) return "Sa";
	return "";
}
