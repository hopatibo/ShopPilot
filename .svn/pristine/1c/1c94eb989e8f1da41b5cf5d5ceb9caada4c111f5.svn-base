// Util.cpp: Implementierung der Klasse CUtil.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "istool.h"
#include "IstoolDoc.h"
#include "Util.h"
#include "CatObj.h"
#include "pilotini.h"
#include "Htmlview.h"
#include "Regex.h"

#include <direct.h>
#include "md5checksum.h"

#define TESTINGS 156

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif



//////////////////////////////////////////////////////////////////////
// Globale DDX Funktionen
//////////////////////////////////////////////////////////////////////

void AFXAPI DDX_Preisangabe(CDataExchange* pDX, int nIDC, CString &str)
{
	TCHAR szWindowText[20];
	HWND hWndCtrl = pDX->PrepareEditCtrl(nIDC);
	if (pDX->m_bSaveAndValidate)
	{
		::GetWindowText(hWndCtrl, szWindowText, 19);

		if (strrchr(szWindowText,TCHAR('.')) && strrchr(szWindowText,TCHAR(',')))
		{
			AfxMessageBox("Es darf kein . zur Abtrennung von Zahlengruppen enhalten sein");
			pDX->Fail();
		} else 
			str = szWindowText;
	}
	else
	{
		::SetWindowText(hWndCtrl, str.GetBufferSetLength(20));
	}
}


void AFXAPI DDX_ArtikelID(CDataExchange* pDX, int nIDC, CString &str)
{
	TCHAR szWindowText[40];
	HWND hWndCtrl = pDX->PrepareEditCtrl(nIDC);
	if (pDX->m_bSaveAndValidate)
	{
		::GetWindowText(hWndCtrl, szWindowText, 39);
		if (strlen(szWindowText) == 0)
		{
			AfxMessageBox((CString)"Geben Sie einen eindeutigen Wert für die Artikelnummer ein\n"
						+ (CString)"Erlaubte Zeichen sind Buchstaben, Zahlen _ und -");
			pDX->Fail();
		} else
			str = szWindowText;
	}
	else
	{
		::SetWindowText(hWndCtrl, str.GetBufferSetLength(40));
	}
}

void AFXAPI DDX_UserID(CDataExchange* pDX, int nIDC, CString &str)
{
	TCHAR szWindowText[40];
	HWND hWndCtrl = pDX->PrepareEditCtrl(nIDC);
	if (pDX->m_bSaveAndValidate)
	{
		::GetWindowText(hWndCtrl, szWindowText, 39);
		if (strlen(szWindowText) > 0)
		{
//			AfxMessageBox("Geben Sie bitte einen eindeutigen Wert für die Kundennummer an");
//			pDX->Fail();
//		} else {
			str = szWindowText;
			if (!CUserData::IsUniqueUserId(str)) {
				AfxMessageBox("Kundennummer (" + str + ") ist schon vorhanden");
				pDX->Fail();
			}
		}
	}
	else
	{
		::SetWindowText(hWndCtrl, str.GetBufferSetLength(40));
	}
}

void AFXAPI DDX_Login(CDataExchange* pDX, int nIDC, CString &str)
{
	TCHAR szWindowText[256];
	HWND hWndCtrl = pDX->PrepareEditCtrl(nIDC);
	if (pDX->m_bSaveAndValidate)
	{
		::GetWindowText(hWndCtrl, szWindowText, 255);
		if (strlen(szWindowText) > 0)
		{
//			AfxMessageBox("Geben Sie bitte einen eindeutigen Wert für den Login Namen an");
//			pDX->Fail();
//		} else { 
			str = szWindowText;
			if (!CUserData::IsUniqueLogin(str)) {
				AfxMessageBox("Login Name ist schon vorhanden");
				pDX->Fail();
			}
		}
	}
	else
	{
		::SetWindowText(hWndCtrl, str.GetBufferSetLength(255));
	}
}

//////////////////////////////////////////////////////////////////////
// Konstruktion/Destruktion
//////////////////////////////////////////////////////////////////////

CMap<int,int,CString,CString> CUtil::TRANStoENTITY;

CString CUtil::file_dialog_last_img_dir;

CString CUtil::file_dialog_last_html_dir;

CUtil::CUtil()
{

}

CUtil::~CUtil()
{}

void CUtil::ReplaceFirst(CString &s, CString Key, int i) {
	CString r;
	r.Format("%d",i);
    ReplaceFirst(s,Key,r);
}

CString CUtil::cr_filter(CString s) {
	int i = 0;
	while (i>=0) {
		i = s.Find("\n");
		if (i >= 0) {
		    CString left = s.Left(i);
			left =  left + " ";
			s = left + s.Right(s.GetLength() - (i + 1));
		}
	}
	return s;
}


CTime CUtil::GetModiTime() {
	// Modification Hook
	return CTime::GetCurrentTime();
}

void CUtil::ReplaceDecimal(CString &s, CString Key,COleCurrency d) {
	CString dec;
	dec = d.Format();
    ReplaceFirst(dec,(CString)",",(CString)".");
    ReplaceFirst(s,Key,dec);
}


void CUtil::ReplaceDecimal(CString &s, CString Key,double d) {
	CString r;
	r.Format("%f",d);
    ReplaceFirst(r,(CString)",",(CString)".");
    ReplaceFirst(s,Key,r);
}


CString CUtil::DecTrenner;

//wandelt importierte Zahlen (als String) in das locale Format
CString CUtil::LocaleNumber(CString s)
{
	s.Replace(",",".");
	lconv* l = localeconv();
	s.Replace(".",l->decimal_point);
	return s;
}


CString CUtil::FormatMoney(CString s,CIstoolDoc *doc) {
	if (DecTrenner.IsEmpty()) {

		// in mytexts.pm TEXT050 sollte das gewünschte Dezimalzeichen stehen
		CString mytexts_pm = pISTOOLDOC->m_shop.m_Catalog + "/" +  CC_mytexts;
		CStdioFile *fh = new CStdioFile(mytexts_pm,CFile::modeRead | CFile::typeText );
		CString ln;
		while(fh->ReadString(ln)) {
			if (ln.Find("TEXT050 ")  >= 0) {
				fh->ReadString(ln);
				if (ln.Find("','") > 0) {
					DecTrenner =","; 
				}
				if (ln.Find("'.'") > 0) {
					DecTrenner ="."; 
				}
				break;
			}
		}
		fh->Close();

		if (DecTrenner.IsEmpty()) {
			DecTrenner =",";
			pISTOOLDOC->m_shop.myMsgBox("Achtung: Kein Dezimaltrenner gefunden.\nDer gewünschte Dezimaltrenner muss in TEXT050 der Datei mytexts.pm stehen");	
		} 
	}
	if (!s.IsEmpty()) {
		if ((s[0] == '.') || (s[0] == ',')) {
				s = "0" + s;
		} 
		// Punkt durch Komma ersetzen
		if (DecTrenner ==",") {
				CUtil::ReplaceFirst(s,(CString)".",(CString)",");} 
		// Punkt Komma durch Punkt ersetzen
		if (DecTrenner ==".") {
				CUtil::ReplaceFirst(s,(CString)",",(CString)".");}
	}
	return s;
}

void CUtil::ReplaceFirst(CString &s, CString Key, CString Replmnt) {
	s.Replace(Key,Replmnt);
}

void CUtil::ReplaceFirst2(CString &s, CString Key, CString Replmnt) {
	int start = s.Find(Key);
	CString temp;
	if (start >= 0) {
		temp = s.Left(start) + Replmnt + s.Right(s.GetLength() - (start + Key.GetLength()));
		s = temp;
	}
}

void CUtil::RemoveIdent(CString &s) {
	int start = 0;
	do {
		start = s.Find("__",start);
		if (start >= 0) {
			int end = s.Find("__",start + 1);
			if ((end-start < 25) && (end >= 0)) {
				s = s.Left(start) + s.Right(s.GetLength() - (end + 2));
			}
		}
	} while (start > 0);
}


// " durch \" ersetzen falls nicht schon \" dasteht
void CUtil::ReplaceFirstQuote(CString &s, CString Key, CString Replmnt) {

	int pos = Replmnt.Find("\"");
	while (pos > 0) {
		if (Replmnt[pos-1] != '\\') {
			Replmnt.Insert(pos,"\\");
			pos = Replmnt.Find("\"",pos+2);
		}
		else 
			pos = Replmnt.Find("\"",pos+1);
	}
	s.Replace(Key,Replmnt);
}




// \n -> \\n
// \r -> \\r
CString CUtil::QuoteExport(CString s) {
	s.Replace("\n","\\n");
	s.Replace("\r","\\r");
	return s;
}


void CUtil::ReplaceFirst(CString &s, CString Key,double d) {
	CString r;
	r.Format("%f",d);
    ReplaceFirst(s,Key,r);
}

CString CUtil::GetToken(CString &s, CString DEL, int &pos) {
	if (pos == -1) return "";
    CString r = s.Right(s.GetLength() - pos);

	if (r.IsEmpty()) {pos = -1; return "";}
	// DEL "," finden quote berücksichtigen
	int i=0;
	int quotecount = 0;
	BOOL delfound = false;
	while (!delfound) {
		i = r.Find(DEL,i);
		if (i == -1) break;
		// prüfen ob mit \ gequotet
		if (( i > 0) && (r[i-1] == '\\')) { // quote entfernen
			r = r.Left(i-1) + r.Right(r.GetLength() - i);
			++quotecount;
		}
		else delfound = true;
	}
	if (delfound) {
		r = r.Mid(0,i);
	 	pos = pos + i +  quotecount + DEL.GetLength();
	} else {
		pos = -1;  // Ende des Strings
	}
	// gequotete Zeichen 
	for (int i =0; i < r.GetLength(); ++i) {
		if ((i + 1) < r.GetLength()) {
			if ((r[i] == '\\') && (r[i+1] == 'n')) { //Newline Zeilenumbruch
				r = r.Left(i) + "\n" + r.Right(r.GetLength() - (i+2));
			}
			if ((r[i] == '\\') && (r[i+1] == 'r')) { // CR Zeilenumbruch
				r = r.Left(i) + "\r" + r.Right(r.GetLength() - (i+2));
			}
			if ((r[i] == '\\') && (r[i+1] == '\\')) { // Backslash
				r = r.Left(i) + "\\" + r.Right(r.GetLength() - (i+2));
			}
		}
	}
	return r;
}

void CUtil::HTMLConv(CString s,CString &r)
{

	if (TRANStoENTITY.GetCount() == 0) {
		TRANStoENTITY.SetAt(128,"&euro;");
		TRANStoENTITY.SetAt(130,"&sbquo;");
		TRANStoENTITY.SetAt(131,"&fnof;");
		TRANStoENTITY.SetAt(132,"&bdquo;");
		TRANStoENTITY.SetAt(133,"&hellip;");
		TRANStoENTITY.SetAt(134,"&dagger;");
		TRANStoENTITY.SetAt(135,"&Dagger;");
		TRANStoENTITY.SetAt(136,"&circ;");
		TRANStoENTITY.SetAt(137,"&permil;");
		TRANStoENTITY.SetAt(138,"&Scaron");
		TRANStoENTITY.SetAt(139,"&lsaquo;");
		TRANStoENTITY.SetAt(140,"&OElig;");
		TRANStoENTITY.SetAt(145,"&lsquo;");
		TRANStoENTITY.SetAt(146,"&rsquo;");
		TRANStoENTITY.SetAt(147,"&ldquo;");
		TRANStoENTITY.SetAt(148,"&rdquo;");
		TRANStoENTITY.SetAt(149,"&bull;");
		TRANStoENTITY.SetAt(150,"&ndash;");
		TRANStoENTITY.SetAt(151,"&mdash;");
		TRANStoENTITY.SetAt(152,"&tilde;");
		TRANStoENTITY.SetAt(153,"&trade;");
		TRANStoENTITY.SetAt(154,"&scaron;");
		TRANStoENTITY.SetAt(155,"&rsaquo;");
		TRANStoENTITY.SetAt(156,"&oelig;");
		TRANStoENTITY.SetAt(159,"&Yuml;");
		TRANStoENTITY.SetAt(160,"&nbsp;");
		TRANStoENTITY.SetAt(161,"&iexcl;");
		TRANStoENTITY.SetAt(162,"&cent;");
		TRANStoENTITY.SetAt(163,"&pound;");
		TRANStoENTITY.SetAt(164,"&curren;");
		TRANStoENTITY.SetAt(165,"&yen;");
		TRANStoENTITY.SetAt(166,"&brvbar;");
		TRANStoENTITY.SetAt(167,"&sect;");
		TRANStoENTITY.SetAt(168,"&uml;");
		TRANStoENTITY.SetAt(169,"&copy;");
		TRANStoENTITY.SetAt(170,"&ordf;");
		TRANStoENTITY.SetAt(171,"&laquo;");
		TRANStoENTITY.SetAt(172,"&not;");
		TRANStoENTITY.SetAt(173,"&shy;");
		TRANStoENTITY.SetAt(174,"&reg;");
		TRANStoENTITY.SetAt(175,"&macr;");
		TRANStoENTITY.SetAt(176,"&deg;");
		TRANStoENTITY.SetAt(177,"&plusmn;");
		TRANStoENTITY.SetAt(178,"&sup2;");
		TRANStoENTITY.SetAt(179,"&sup3;");
		TRANStoENTITY.SetAt(180,"&acute;");
		TRANStoENTITY.SetAt(181,"&micro;");
		TRANStoENTITY.SetAt(182,"&para;");
		TRANStoENTITY.SetAt(183,"&middot;");
		TRANStoENTITY.SetAt(184,"&cedil;");
		TRANStoENTITY.SetAt(185,"&sup1;");
		TRANStoENTITY.SetAt(186,"&ordm;");
		TRANStoENTITY.SetAt(187,"&raquo;");
		TRANStoENTITY.SetAt(188,"&frac14;");
		TRANStoENTITY.SetAt(189,"&frac12;");
		TRANStoENTITY.SetAt(190,"&frac34;");
		TRANStoENTITY.SetAt(191,"&iquest;");
		TRANStoENTITY.SetAt(192,"&Agrave;");
		TRANStoENTITY.SetAt(193,"&Aacute;");
		TRANStoENTITY.SetAt(194,"&Acirc;");
		TRANStoENTITY.SetAt(195,"&Atilde;");
		TRANStoENTITY.SetAt(196,"&#196;");
		TRANStoENTITY.SetAt(197,"&Aring;");
		TRANStoENTITY.SetAt(198,"&AElig;");
		TRANStoENTITY.SetAt(199,"&Ccedil;");
		TRANStoENTITY.SetAt(200,"&Egrave;");
		TRANStoENTITY.SetAt(201,"&Eacute;");
		TRANStoENTITY.SetAt(202,"&Ecirc;");
		TRANStoENTITY.SetAt(203,"&Euml;");
		TRANStoENTITY.SetAt(204,"&Igrave;");
		TRANStoENTITY.SetAt(205,"&Iacute;");
		TRANStoENTITY.SetAt(206,"&Icirc;");
		TRANStoENTITY.SetAt(207,"&Iuml;");
		TRANStoENTITY.SetAt(208,"&ETH;");
		TRANStoENTITY.SetAt(209,"&Ntilde;");
		TRANStoENTITY.SetAt(210,"&Ograve;");
		TRANStoENTITY.SetAt(211,"&Oacute;");
		TRANStoENTITY.SetAt(212,"&Ocirc;");
		TRANStoENTITY.SetAt(213,"&Otilde;");
		TRANStoENTITY.SetAt(214,"&#214;");
		TRANStoENTITY.SetAt(215,"&times;");
		TRANStoENTITY.SetAt(216,"&Oslash;");
		TRANStoENTITY.SetAt(217,"&Ugrave;");
		TRANStoENTITY.SetAt(218,"&Uacute;");
		TRANStoENTITY.SetAt(219,"&Ucirc;");
		TRANStoENTITY.SetAt(220,"&#220;");
		TRANStoENTITY.SetAt(221,"&Yacute;");
		TRANStoENTITY.SetAt(222,"&THORN;");
		TRANStoENTITY.SetAt(223,"&#223;");
		TRANStoENTITY.SetAt(224,"&agrave;");
		TRANStoENTITY.SetAt(225,"&aacute;");
		TRANStoENTITY.SetAt(226,"&acirc;");
		TRANStoENTITY.SetAt(227,"&atilde;");
		TRANStoENTITY.SetAt(228,"&#228;");
		TRANStoENTITY.SetAt(229,"&aring;");
		TRANStoENTITY.SetAt(230,"&aelig;");
		TRANStoENTITY.SetAt(231,"&ccedil;");
		TRANStoENTITY.SetAt(232,"&egrave;");
		TRANStoENTITY.SetAt(233,"&eacute;");
		TRANStoENTITY.SetAt(234,"&ecirc;");
		TRANStoENTITY.SetAt(235,"&euml;");
		TRANStoENTITY.SetAt(236,"&igrave;");
		TRANStoENTITY.SetAt(237,"&iacute;");
		TRANStoENTITY.SetAt(238,"&icirc;");
		TRANStoENTITY.SetAt(239,"&iuml;");
		TRANStoENTITY.SetAt(240,"&eth;");
		TRANStoENTITY.SetAt(241,"&ntilde;");
		TRANStoENTITY.SetAt(242,"&ograve;");
		TRANStoENTITY.SetAt(243,"&oacute;");
		TRANStoENTITY.SetAt(244,"&ocirc;");
		TRANStoENTITY.SetAt(245,"&otilde;");
		TRANStoENTITY.SetAt(246,"&#246;");
		TRANStoENTITY.SetAt(247,"&divide;");
		TRANStoENTITY.SetAt(248,"&oslash;");
		TRANStoENTITY.SetAt(249,"&ugrave;");
		TRANStoENTITY.SetAt(250,"&uacute;");
		TRANStoENTITY.SetAt(251,"&ucirc;");
		TRANStoENTITY.SetAt(252,"&#252;");
		TRANStoENTITY.SetAt(253,"&yacute;");
		TRANStoENTITY.SetAt(254,"&thorn;");
		TRANStoENTITY.SetAt(255,"&yuml;");
	}

	r ="";
	LPTSTR p = s.GetBuffer(65536);
	int l = s.GetLength();
	for(int i=0; i < l; ++i) {
		CString entity;
		if (TRANStoENTITY.Lookup( (unsigned char) p[i],entity)) {
			r+= entity;
		} 
		else {
			r+= (CString) p[i];
		} 
	}
}

CString CUtil::UTF8toANSI(CString str) {
	str.Replace("&#228;","ä");
	str.Replace("&#196;","Ä");
	str.Replace("&#246;","ö");
	str.Replace("&#214;","Ö");
	str.Replace("&#252;","ü");
	str.Replace("&#220;","Ü");
	str.Replace("&#223;","ß");

	return str;
}

// für ESCAPE FÜR SQL
CString CUtil::ConvDB(CString s) {
	s.Replace("'","''");
	s.Replace("\\","\\\\");
	return s;
}

CString CUtil::HTMLConvDBnoCR(CString s) {
	s.Replace("\n","");
	s.Replace("\r","");
	return(HTMLConvDB(s));
}

CString CUtil::HTMLConvDB(CString s) {
	CString r,k;
	r = ConvDB(s);
	HTMLConv(r,k);
	return k;
}


void CUtil::HTMLConvDB(CString s, CString &r) {
	CString k;
	k = ConvDB(s);
	HTMLConv(k,r);
}

BOOL CUtil::IsAscii(CString &s) {
	// detail immer binaer
//	if (s == CC_detail_cat) return FALSE;
	int i = s.Find(".");
	CString ext = s.Right(s.GetLength() - i );
	if (ext == ".cgi")	return TRUE;
	if (ext == ".cat")	return TRUE;
	if (ext == ".html")	return TRUE;
	if (ext == ".htm")	return TRUE;
	if (ext == ".txt")	return TRUE;
	if (ext == ".pm")	return TRUE;
	if (ext == ".pl")	return TRUE;
	if (ext == ".ipl")	return TRUE; //included perl
	if (ext == ".xml")	return TRUE;
	if (ext == ".css")	return TRUE;
	if (ext == ".skey")	return TRUE; // ESD Schlüsseldatei
	return FALSE;
}

// True, wenn file existiert
BOOL CUtil::FileExists(CString &s) {
	CFileStatus status;
	return CFile::GetStatus( s, status );   // static function
}
// True, wenn dir existiert/angelegt wurde und datei geschrieben
BOOL CUtil::SaveFile(CString filename,CString &Content, CString dir) {
	char actdir[_MAX_PATH];
	if (_getcwd( actdir, _MAX_PATH )) {
		if (_chdir(dir)  != NULL) {
			_mkdir(dir); // anlegen falls es nicht existiert
		}
		try {
			CFile f;
			f.Open(dir + "\\" + filename,CFile::modeWrite | CFile::modeCreate);
			f.Write(Content.GetBuffer(31128),Content.GetLength());
			f.Close();
			_chdir(actdir);
			return true;
		}
		catch (...) {
			return false;
		}
	}
	return false;
}

BOOL CUtil::DirExists(CString &s,BOOL msg) {
	char actdir[_MAX_PATH];
	if (_getcwd( actdir, _MAX_PATH )) {
		if (_chdir(s)  == NULL) {
			// alles ok Verzeichnis existiert
			_chdir(actdir);
			return TRUE;
		} else {
			if (msg) AfxMessageBox(s + "\nVerzeichnis nicht gefunden.\nÜberpüfen Sie die Pfadangabe.");
			return FALSE;
		}
	}
	return FALSE;
}

// Extrahiert das Verzeichnis
CString CUtil::GetDir(CString Path) {
	int len = Path.GetLength();
	for( int i = len - 1; i >= 0; --i) {
		char c = Path[i];
		if ((Path[i] == '/') || (Path[i] == '\\')) {
			CString s = Path.Left(i);
			s.Replace('/','\\');
			return s;
		}
	}
    return "";
}

const static CString ENTITY_NAMES[] = { 
		"Aacute",
		"aacute",
		"Acirc",
		"acirc",
		"acute",
		"AElig",
		"aelig",
		"Agrave",
		"agrave",
		"amp",
		"apos",
		"Aring",
		"aring",
		"Atilde",
		"atilde",
		"Auml",
		"auml",
		"brvbar",
		"Ccedil",
		"ccedil",
		"cedil",
		"cent",
		"copy",
		"curren",
		"deg",
		"divide",
		"Eacute",
		"eacute",
		"Ecirc",
		"ecirc",
		"Egrave",
		"egrave",
		"ETH",
		"eth",
		"Euml",
		"euml",
		"frac12",
		"frac14",
		"frac34",
		"gt",
		"Iacute",
		"iacute",
		"Icirc",
		"icirc",
		"iexcl",
		"Igrave",
		"igrave",
		"iquest",
		"Iuml",
		"iuml",
		"laquo",
		"lt",
		"macr",
		"micro",
		"middot",
		"nbsp",
		"not",
		"Ntilde",
		"ntilde",
		"Oacute",
		"oacute",
		"Ocirc",
		"ocirc",
		"Ograve",
		"ograve",
		"ordf",
		"ordm",
		"Oslash",
		"oslash",
		"Otilde",
		"otilde",
		"Ouml",
		"ouml",
		"para",
		"plusmn",
		"pound",
		"quot",
		"raquo",
		"reg",
		"sect",
		"shy",
		"sup1",
		"sup2",
		"sup3",
		"szlig",
		"THORN",
		"thorn",
		"times",
		"Uacute",
		"uacute",
		"Ucirc",
		"ucirc",
		"Ugrave",
		"ugrave",
		"uml",
		"Uuml",
		"uuml",
		"Yacute",
		"yacute",
		"yen"
	};

const static int ENTITY_DEF[] = {
		193,
		225,
		194,
		226,
		180,
		198,
		230,
		192,
		224,
		38,
		39,
		197,
		229,
		195,
		227,
		196,
		228,
		166,
		199,
		231,
		184,
		162,
		169,
		164,
		176,
		247,
		201,
		233,
		202,
		234,
		200,
		232,
		208,
		240,
		203,
		235,
		189,
		188,
		190,
		62,
		205,
		237,
		206,
		238,
		161,
		204,
		236,
		191,
		207,
		239,
		171,
		60,
		175,
		181,
		183,
		160,
		172,
		209,
		241,
		211,
		243,
		212,
		244,
		210,
		242,
		170,
		186,
		216,
		248,
		213,
		245,
		214,
		246,
		182,
		177,
		163,
		34,
		187,
		174,
		167,
		173,
		185,
		178,
		179,
		223,
		222,
		254,
		215,
		218,
		250,
		219,
		251,
		217,
		249,
		168,
		220,
		252,
		221,
		253,
		165
	};

// HTML Entities durch entsprechende Latin1 Zeichen ersetzen.
CString CUtil::HTMLEntities2Latin1(CString buf) {
	for (int i = 0; i < 100; i++) {
		CString name = ENTITY_NAMES[i];
		int     id   = ENTITY_DEF[i];

		CString searchterm = "";
		
		searchterm.Format("&#%d;", id);
		buf.Replace(searchterm, CString((char)id));

		searchterm.Format("&%s;", name);
		buf.Replace(searchterm, CString((char)id));
	}
	return buf;
}

CString CUtil::Utf82Ansi(CString buf) {
	int len =  buf.GetLength();
	WCHAR *buf_ansi = new WCHAR[len+1];
	memset(buf_ansi, 0, len+1);
	int len_ansi = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, buf, len, buf_ansi, len+1);
	len_ansi = WideCharToMultiByte(CP_ACP, 0, buf_ansi, len_ansi, buf.GetBuffer(),len, NULL, NULL);
	buf.Truncate(len_ansi);
	return buf;
}


// Konvertiert HTML Zeichen nach ansi
// Ist bei import aus der Produktions-DB notwendig
CString CUtil::FromHTML(CString buf) {
	buf.Replace("&#252;","ü");
	buf.Replace("&#220;","Ü");
	buf.Replace("&#228;","ä");
	buf.Replace("&#196;","Ä");
	buf.Replace("&#246;","ö");
	buf.Replace("&#214;","Ö");
	buf.Replace("&#223;","ß");

	buf.Replace("&uuml;","ü");
	buf.Replace("&Uuml;","Ü");
	buf.Replace("&auml;","ä");
	buf.Replace("&Auml;","Ä");
	buf.Replace("&ouml;","ö");
	buf.Replace("&Ouml;","Ö");
	buf.Replace("&szlig;","ß");

	return buf;
}


CString CUtil::xdecrypt(CString l, int key) {
	int len = l.GetLength();
	int k;
	CString s ="";
	for( int i = 0; i < len; i= i + 2) {
		if ((l[i] > '9') && ( l[i+1] > '9') ) 
		s =  s + (char) (0xFF & ((l[i] - 'a' + 10) * 16 + l[i+1] - 'a' + 10));
		else if ((l[i] > '9') && ( l[i+1] <= '9') )
		s =  s + (char) (0xFF & ((l[i] - 'a' + 10) * 16 + l[i+1] - '0'));
		else if ((l[i] <= '9') && ( l[i+1] > '9') )
		s =  s + (char) (0xFF & ((l[i] - '0') * 16 + l[i+1] - 'a' + 10));
		else
		s =  s + (char) (0xFF & ((l[i] - '0') * 16 + l[i+1] - '0'));
	}
	CString r = s;
	for( int i = 0; i < len/2; ++i) {
		if (i%4 == 0)
			k = key;
		r.SetAt(i,s.GetAt(i) ^ (k & 0xFF));
		k = k >> 8;		
	}
	return r;
}

BOOL CUtil::GetFile(CString src, CString dest)
{
	if (src.CompareNoCase (dest)) {
 		AfxMessageBox(src + "\nwird in das Projektverzeichnis kopiert",MB_ICONINFORMATION);
		if (!CopyFile(src,dest,FALSE)) return FALSE;
		// touch file
		CFileStatus s;
		CFile::GetStatus(dest,s);
		s.m_mtime = CTime::GetCurrentTime();
		CFile::SetStatus(dest,s);
	}
	return TRUE;
}

CString CUtil::xGetFile(CString filename, CString VorlagenVerz) {
	CString src,dest, AStr1, AStr2;
	src = filename.Left(VorlagenVerz.GetLength());
	if (src.CompareNoCase(VorlagenVerz)) {
		// liegt nicht im Vorlagenvez. oder untergeordneten Verz.
		if (IDYES == AfxMessageBox((CString)"Soll\n" + filename + "\nin das Projektverzeichnis kopiert werden ?",MB_YESNO)) {
			CString fn = filename.Right(filename.GetLength() - filename.ReverseFind('\\') - 1);
			dest = VorlagenVerz + "\\" + fn;
			if (!CopyFile(filename,dest,FALSE)) return (CString) "";
			// touch file
			CFileStatus s;
			CFile::GetStatus(dest,s);
			s.m_mtime = CTime::GetCurrentTime();
			CFile::SetStatus(dest,s);
		}
	} else dest = filename;
	dest = dest.Right(dest.GetLength() - VorlagenVerz.GetLength());
	dest.Replace('\\', '/');
	if (!dest.IsEmpty())
		if (dest[0] == '/')
			dest = dest.Right(dest.GetLength() - 1);
	return dest;
}

int CUtil::xGetFile(CStringList* pListIn, CStringList* pListOut, CString VorlagenVerz) {
	ASSERT(pListIn);
	ASSERT(pListOut);

	pListOut->RemoveAll();
	int res = 0;
	CString temp;
	POSITION pos = pListIn->GetHeadPosition();
	while (pos) {
		temp = xGetFile(pListIn->GetAt(pos), VorlagenVerz);
		if (!temp.IsEmpty()) {
			pListOut->AddTail(temp);
			res++;
		}
		pListIn->GetNext(pos);
	}
	return res;
}


PROCESS_INFORMATION* CUtil::StartLiveView(CString root,CString cgi,CString cat,CString port) {

	CString lv = "\"" + ((CIstoolApp*)AfxGetApp())->m_ProgDir +  "\\liveview.exe\" \""
		          + root + "\" \"" + cgi + "\" \"" + cat + "\" \"" + port + "\"";

    STARTUPINFO si;
    PROCESS_INFORMATION *ppi = new PROCESS_INFORMATION;

    ZeroMemory( &si, sizeof(si) );
    si.cb = sizeof(si);
	si.dwFlags = STARTF_USESHOWWINDOW;
	si.wShowWindow = SW_MINIMIZE;

    // Start the child process. 
    if( !CreateProcess( NULL, // No module name (use command line). 
        lv.GetBuffer(1000), // Command line. 
        NULL,             // Process handle not inheritable. 
        NULL,             // Thread handle not inheritable. 
        FALSE,            // Set handle inheritance to FALSE. 
		NULL,             // DETACHED_PROCESS, // no console. 
        NULL,             // Use parent’s environment block. 
        NULL,             // Use parent’s starting directory. 
        &si,              // Pointer to STARTUPINFO structure.
        ppi )             // Pointer to PROCESS_INFORMATION structure.
    ) 
	{
		AfxMessageBox("CreateProcess failed.\n" + lv);
		return NULL;
	}
	else {
		return ppi;
    }
}

bool CUtil::StopLiveView(PROCESS_INFORMATION** pp_liveviewpi) {
	if (pp_liveviewpi) {
		if (*pp_liveviewpi) {
			TerminateProcess((*pp_liveviewpi)->hProcess,0);

			CloseHandle( (*pp_liveviewpi)->hProcess );
			CloseHandle( (*pp_liveviewpi)->hThread );
			delete *pp_liveviewpi;
			*pp_liveviewpi =  NULL;

			return true;
		}
    }
	return false;
}

PROCESS_INFORMATION* CUtil::RestartLiveView(PROCESS_INFORMATION** pp_liveviewpi) {
	if (CUtil::StopLiveView(pp_liveviewpi)) {
		Sleep(500);
	}

	CString Cgi;
	if (!pISTOOLDOC->m_shop.LocCgiOnSrvAlias.IsEmpty())
		Cgi = pISTOOLDOC->m_shop.LocCgiOnSrvAlias;
	else
		Cgi = pISTOOLDOC->m_shop.LocCgiOnServer;

	CString port;
	int i = pISTOOLDOC->m_shop.LocWebServer.Find(":",10);
	if (i >= 10) {
		port = pISTOOLDOC->m_shop.LocWebServer.Right(pISTOOLDOC->m_shop.LocWebServer.GetLength() - i - 1);
	} else port = "80";

	if (!(  Cpilotini::GetSPilotProfileString("liveview","status")==(CString)"off")) {
		return CUtil::StartLiveView(pISTOOLDOC->m_shop.m_Catalog,
									Cgi + "/",
									pISTOOLDOC->m_shop.CatalogOnServer + "/",port);
	}

	return NULL;
}

CString CUtil::GetConnectUserId(CString c, int type) {
	int i = 0;
	while (i > -1) {
		CString s = c.Tokenize(";", i);
		int j = 0;
		CString token = s.Tokenize("=", j);
		if (token == "UID") {
			return s.Tokenize("=", j);
		}
	}
	return "";
}	

//Datenbank aus Connectstring
//
CString CUtil::GetConnectDB(CString c, BOOL remote) {
	CString pre;
	CString n;
	int i;
	if (remote) { //remote
		i = c.Find(n="DB=");  //MySQL alt
		if (i < 0)
			i = c.Find(n="DATABASE=");  //MySQL neu 39
		if (i < 0)  {
			i = c.Find(n="DSN="); //ODBC Datenbank
			if (i < 0)  return "";
			else pre = "ODBC:";
		} else pre = "mysql:";
	} else { //lokal nur über ODBC oder Gateway
		int type  = IsGatewayConnect(c);
		if (type == 1) {
			i = c.Find(n="GATEWAY;");  //Gateway enfernen
			if (i >= 0) {
				c.Replace("\"",""); // " entfernen
				c.Replace("/","\\\\"); // / quoten --> "\\"
				return  (CString) "ODBC:"  + c.Mid(i+n.GetLength(),c.GetLength()-n.GetLength()) + ";";
			}
		} 
		if (type == 2) { // für  Eingabedialog
			i = c.Find(n="DATABASE=");  //Gateway enfernen
			pre  ="";
		} 
		if (type == 0) { // kein Gateway
			if (IsDriverConnect(c)) { // Driver Connect
				return "ODBC:" + c;
			} else {
				i = c.Find(n="DSN="); //ODBC Datenbank
				if (i < 0)  return "";
				else pre = "ODBC:";
			}
		}
	}
	i += n.GetLength(); // Länge des Namens 
	int k  = c.Find(";",i);
	return pre + c.Mid(i,k-i);
}	

//DSN aus Connectstring
CString CUtil::GetDSN(CString c) {
	int i = 0;
	while (i > -1) {
		CString s = c.Tokenize(";", i);
		int j = 0;
		CString token = s.Tokenize("=", j);
		if (token == "DSN") {
			return s.Tokenize("=", j);
		}
	}
	return "";
}	

CString CUtil::GetConnectPwd(CString c, int type) {
	int i = 0;
	while (i > -1) {
		CString s = c.Tokenize(";", i);
		int j = 0;
		CString token = s.Tokenize("=", j);
		if ((token == "PASSWORD") || (token == "PWD")) {
			return s.Tokenize("=", j);
		}
	}
	return "";
}  


// ist es ein Gateway Connect-String ?
//  0  = nein
//  1 = ja Access
//  2 = ja mysql
int CUtil::IsGatewayConnect(CString c) {
	int i = 0;
	CString s = c.Tokenize(";", i);
	if (s != "GATEWAY") return 0;				// Erstes Token != GATEWAY? => Kein Gateway
	
	while (i > -1) {
		CString s = c.Tokenize(";", i);
		int j = 0;
		CString token = s.Tokenize("=", j);
		if (token == "DBQ") {					// Access-Gateway
			return 1;							
		}
	}	
	return 2;									// MySQL-Gateway
}


// ist es ein Driver Connect-String ?
//  0  = nein
//  1 = ja 
int CUtil::IsDriverConnect(CString c) {
	int i = 0;
	CString s = c.Tokenize("=", i);
	if (s != "DRIVER") return 0;				// Erstes Token != DRIVER? => Kein Gateway
	return 1;							
}

// Funktion bildet den nur intern verwendeten Datasource Name 
// vom Type Gateway
// "GATEWAY;DRIVER={<name>};DBQ="<name>"
CString CUtil::BuildGatewayAccessDSN(CString driver, CString mdbfile) {
	return (CString) "GATEWAY;DRIVER={" + driver + "};DBQ=\"" + mdbfile +"\"";
}
// Funktion bildet den nur intern verwendeten Datasource Name 
// vom Type Gateway
// "GATEWAY;DATABASE=<name>;UID=<name>;PASSWORD=<name>"
CString CUtil::BuildGatewayMysqlDSN(CString dbname, CString dbuser,CString dbpassword) {
	return (CString) "GATEWAY;DATABASE=" + dbname + ";UID="
		   + dbuser + ";PASSWORD=" + dbpassword + ";";
}

CString CUtil::GetConnectDriver(CString c,int type) {
	int i = 0;
	while (i > -1) {
		CString s = c.Tokenize(";", i);
		int j = 0;
		CString token = s.Tokenize("=", j);
		if (token == "DRIVER") {
			CString value = s.Tokenize("=", j);
			value.Replace("{","");
			value.Replace("}","");
			return value;
		}
	}
	return "";
}
CString CUtil::GetConnectMdbFile(CString c,int type) {
	int i = 0;
	while (i > -1) {
		CString s = c.Tokenize(";", i);
		int j = 0;
		CString token = s.Tokenize("=", j);
		if (token == "DBQ") {
			CString value = s.Tokenize("=", j);
			value.Replace("\"","");
			return value;
		}
	}
	return "";
}





// Prefix drei letzten Buchstaben/Zahlen des Dateinamens gross
// Erstes Zeichen Buchstabe
CString CUtil::GetTablePrefix(CIstoolDoc *pd, BOOL bForcePrefixEnabled) {
	if (pd->m_shop.bool_prefixenable || bForcePrefixEnabled) {
		CString temp = pd->GetPathName();
		temp.MakeReverse();
		temp = temp.Mid(4,3);
		temp.MakeReverse();
		temp.MakeUpper();
		//nur alpha Zeichen erlauben
		if(!isalpha(temp[0])) {
			temp.SetAt(0,'X');
		}
		//nur alphanumerische Zeichen erlauben
		if(!isalnum(temp[1])) {
			temp.SetAt(1,'Y');
		}
		//nur alphanumerische Zeichen erlauben
		if(!isalnum(temp[2])) {
			temp.SetAt(2,'Z');
		}
		return temp + (CString)"_";	
	} else
		return ""; //kein Prefix
}

CString CUtil::i2s(int i) {
	CString s;
	s.Format("%d",i);
	return s;
};

CString CUtil::f2s(float f) {
	CString s;
	s.Format("%f",f);
	s.Replace(',', '.');
	return s;
};


CString CUtil::c2s(COleCurrency c) {
	CString s;
	s=c.Format();
	s.Replace(',', '.');
	return s;
};

// String mit Betrag "xxxx.xx", "xxxx,xx" oder "xxxx" in ganze Cent wandeln
int CUtil::s2cent(CString s) {
	int i = 0;
	CString nk,vk;

	i= s.Find('.',0);
	if (i < 0) i= s.Find(',',0);

	if (i >= 0) { 
		s += "00"; // auch xxx,x oder xxx. berücksichtigen
		vk = s.Left(i);
		nk = s.Right(s.GetLength() - i -1);
		nk = nk.Left(2); //sicherheitshalber
	} else { // natürliche Zahl
		vk = s;
	}
	return atoi(vk) * 100 + atoi(nk);
};

// Cent String Betrag "xxxx" ganze Cent in COLECurrency wandeln
COleCurrency CUtil::cents2c(CString s) {
	int i = atoi(s);
	COleCurrency c(int(i/100),i%100);
	return c;
}

// COLECurrency wandeln in Cent String Betrag "xxxx" ganze Cent 
CString CUtil::c2cents(COleCurrency c) {
	long v = c.m_cur.Hi + c.m_cur.Lo/10000;
	v = v * 100;
	CString s;
	s.Format("%d",v);
	return s;	
}

// CTime wandeln in String unix timestamp 
CString CUtil::d2s(CTime d) {
	CString s;
	__time64_t t = d.GetTime();
	s.Format("%ld",t);
	return s;	
}

BOOL CUtil::Decode(CString dom,CString lkey) 
{

	#define POLY 0x81740407
	unsigned long reg = 1023 * 73;

	if (m_isdecode) return TRUE;
	if (lkey.IsEmpty() || dom.IsEmpty()) return FALSE;
	
	CString tmp = dom;
	tmp.MakeLower();
	if (!tmp.Find("http://")) //http am Anfang
		tmp = tmp.Right(tmp.GetLength() -7);
	if (!tmp.Find("https://")) //http am Anfang
		tmp = tmp.Right(tmp.GetLength() -8);
	CString domain =tmp;
	for (int i = 0; i < domain.GetLength(); ++i) {
		char x =  domain[i];
		for (int n = 0; n < 8; ++n) {
			int in  = x & 1;
			int out = 0;
			if (reg & 0x80000000) out = POLY;
			reg = reg ^ POLY;
			reg = reg << 1;
			reg = ((in ^ out) & 1) | reg;
			x = x >> 1;
		}
	}

	// zur Verschlüsselung der FTP Übertragung
	m_old_licensekey = (int) reg;

	int n;
	BYTE result[16]; 
	for (n=0; n < 4; ++n) {
		result[n] = (char) (reg & 0xff);
		reg = reg/256;
	}


	BYTE xor[16];
	n=0;

	CString in;
	for (int k=0; k < lkey.GetLength(); ++k) {
		if (lkey[k] == '-') continue;
		in += lkey[k];
	}
	in.MakeUpper();
 	for (int k=0; k < in.GetLength(); ++k) {
		int v;
		if ((int(in[k]) >= int('0')) &&  (int(in[k]) <= int('9')) ) 
			v= int(in[k]) - int('0');
		else 
			if ((int(in[k]) >= int('A')) &&  (int(in[k]) <= int('F'))  )
				v= int(in[k]) - int('A') + 10;
		if ((k%2) == 0) {
			xor[k/2] = 16*v;
		} else {
			xor[k/2] += v;
		}
	} 
	

	BYTE checksum[40];
	BOOL found;
	int i;
	for (i =0; i < (TESTINGS +1); ++i)  {
		result[4] = i;
		found = TRUE;
		
		CString MD5Check = CMD5Checksum::GetMD5(result,5);
		for (int k=0; k < MD5Check.GetLength();++k) {
			checksum[k] = MD5Check[k];
		}

		for (int k = 0; k < 4; ++k) {
			if ((xor[k] != (checksum[k] ^ result[k])) ) {
				found = FALSE;
				break;
			}
		}
		if (found) break;
	}


	int check = i;

	if (!found) {return FALSE; } 

	for (int k = 0; k < 14; ++k) {
		result[k] = xor[k] ^ checksum[k];
	}

	int sum=0;
	for (int i = 0; i < 14; ++i) {
		sum += result[i];
	}
	sum = sum % (TESTINGS +1);

	if (sum != check) {return FALSE; } 
	
	n = 4;
	m_lizenzdatum = result[n] + 256*result[n+1]; 
	
	n = 6;
	m_gueltigkeitsdauer = result[n];

	n = 7;
	m_anzartikel = result[n] + 256*result[n+1];

	n = 9;
	m_anzsubkataloge=result[n];
	if (result[n] == 251)  m_anzsubkataloge =  500;
	if (result[n] == 252)  m_anzsubkataloge = 2000;
	if (result[n] == 253)  m_anzsubkataloge = 5000;

	n = 10;
	m_anzhaendler= result[n];
	if (result[n] == 251)  m_anzhaendler =  500;
	if (result[n] == 252)  m_anzhaendler = 2000;
	if (result[n] == 253)  m_anzhaendler = 5000;

	n = 11;
	m_esd	     = (BOOL)((result[n] & 1) > 0);
	//Wird nicht mehr verwendet! m_cdenabler  = (BOOL)((result[n] & 2) > 0);
	//jetzt m_ol2x
	m_ol2x		 = (BOOL)((result[n] & 2) > 0);
	m_go		 = (BOOL)((result[n] & 4) > 0);
	m_optionb    = (BOOL)((result[n] & 8) > 0);
	m_optionc    = (BOOL)((result[n] & 16) > 0);
	m_enterprise = (BOOL)((result[n] & 32) > 0);
	m_ol2		 = (BOOL)((result[n] & 64) > 0);
	m_md		 = (BOOL)((result[n] & 128) > 0);

	n = 12;
//	m_provider_id.Format("%d",result[n]);

	n = 13;
	//m_md		 = (BOOL)((result[n] & 1) > 0);

	m_isdecode = TRUE;
	return TRUE;
}
int CUtil::LicenseGetHaendler(CString domain,CString skey)
{
	if (!CUtil::Decode(domain,skey)) return 0;
	if (m_anzhaendler == 0) m_anzhaendler = 10;
	return m_anzhaendler;
}

int CUtil::LicenseGetSubCats(CString domain,CString skey)
{
	if (!CUtil::Decode(domain,skey)) return 0;
	return m_anzsubkataloge;
}

// SP FORMS
BOOL CUtil::LicenseGetOptionb(CString domain,CString skey)
{
	if (!CUtil::Decode(domain,skey)) return FALSE;
	return m_optionb;
}

BOOL CUtil::LicenseGetStaticBuilder(CString domain,CString skey)
{
	if (!CUtil::Decode(domain,skey)) return FALSE;
	return m_optionc;
}

BOOL CUtil::LicenseGetESD(CString domain,CString skey)
{
	if (!CUtil::Decode(domain,skey)) return FALSE;
	return m_esd;
}

BOOL CUtil::LicenseGetMultiDomain(CString domain,CString skey)
{
	if (!CUtil::Decode(domain,skey)) return FALSE;
	return m_md;
}

BOOL CUtil::IsStaticBuilderRegistered() {
	if (CUtil::LicenseGetStaticBuilder(pISTOOLDOC->m_shop.WebServer,pISTOOLDOC->m_shop.LicenseKey)) {
			return TRUE;
	}
	return FALSE;
}


BOOL CUtil::IsStaticBuilderMDRegistered() {
	if (CUtil::LicenseGetMultiDomain(pISTOOLDOC->m_shop.WebServer,pISTOOLDOC->m_shop.LicenseKey)) {
		if (CUtil::LicenseGetStaticBuilder(pISTOOLDOC->m_shop.WebServer,pISTOOLDOC->m_shop.LicenseKey)) {
			return TRUE;
		}
	}
	return FALSE;
}

void CUtil::ShowInvalidLicense(CString strErrorCode) {
	AfxMessageBox("Lizenz ist für die gewünschte Operation nicht gültig.\n\
Bitte fordern Sie einen entsprechenden Lizenzschlüssel an.\nFehler: " + strErrorCode);

	/* Fehlercodes:
		LE1000: Forms nicht lizenziert
		LE1001: Zuviele Händler
		LE1002: Lizenz ungültig
		LE1003: Zuviele Subkataloge
		LE1004: Zuviele Subkataloge (offline mehr als 5)
		LE1005: Zuviele Subkataloge
		LE1006: Forms nicht lizenziert
		LE1007: DEMO - Online mehr als 200 Statements
		LE1008: DEMO - Offline mehr als 1000 Statements
		LE2002: Zuviele Artikel
	*/
};


BOOL CUtil::LicenseGetOL2(CString domain,CString skey)
{
	if (!CUtil::Decode(domain,skey)) return FALSE;
	return (m_ol2 || m_ol2x ); 
}


BOOL CUtil::LicenseGetOL2x(CString domain,CString skey)
{
	if (!CUtil::Decode(domain,skey)) return FALSE;
	return m_ol2x;
}


//Lizenz Voreinstellungen
BOOL CUtil::m_isdecode = FALSE;
BOOL CUtil::m_esd= FALSE;
BOOL CUtil::m_go= FALSE;
BOOL CUtil::m_optionb= FALSE;
BOOL CUtil::m_optionc= FALSE;
BOOL CUtil::m_enterprise= FALSE;
int CUtil::m_anzartikel= 0;
int CUtil::m_anzsubkataloge = 10;
int CUtil::m_anzhaendler = 10;
int CUtil::m_gueltigkeitsdauer = 0;	
int CUtil::m_lizenzdatum = 0;
int CUtil::m_old_licensekey=0;
BOOL CUtil::m_ol2 = FALSE;
BOOL CUtil::m_ol2x = FALSE;
BOOL CUtil::m_md = FALSE;

BOOL CUtil::IsLicenseValid(CString domain,CString skey)
{
	if (!CUtil::Decode(domain,skey)) return FALSE;
	if (m_gueltigkeitsdauer) {
		//Erstellungs Datum
		CTime start(2002,1,1,0,0,0);
		CTime t = CTime::GetCurrentTime();
		int days = (int) ((t - start).GetTotalHours())/24;
		if (!((days - m_lizenzdatum >= 0)
			&& (days - m_lizenzdatum <= m_gueltigkeitsdauer)))
			return FALSE;
	}
	return TRUE;
}

BOOL CUtil::IsLicenseRangeValid(CString domain,CString  skey, int itemcount) {
	if (!CUtil::Decode(domain,skey)) return FALSE;
#if defined _DEMO  //Codemäßig auf 1000  begrenzen
	if (itemcount > 1010) return FALSE;
#endif
	if (m_anzartikel == 0) return TRUE; // nicht begrenzte Versionen
	if ((m_anzartikel + 10) < itemcount) return FALSE;

	return TRUE;
}


CString CUtil::LicenseTyp(CString domain,CString skey)
{
	CUtil::m_isdecode = FALSE; // noch nicht decodiert
	if (!CUtil::Decode(domain,skey)) return "ungültig";
	CString res;
	if (m_enterprise) {
		res = "Enterprise ";
		CString type;
		CString count;
		//Voraussetzung für OL(x) Lizenzen
		count.Format(" %d/%d ",m_anzsubkataloge,m_anzhaendler);

		if ((m_anzsubkataloge >= 20) && (m_anzhaendler >= 10))
			if (m_ol2)	{
				type = " OL2(" +  count + ")";
				if (m_ol2x)	{
					type = " OL2x("  +  count + ")";
				}
			}
			else type = " OL(pre)("  +  count + ")";
		else {
			if (m_anzsubkataloge == 0) {
				type = " Basic";		
			}
			else {
				type = count;
			}
		}
		if (m_md) {
			res += "MD";
		} else {
			if (m_anzhaendler == 1)
				res += "BC";
			else 
				res += "BB";
		}
		
		res += type;
		if (m_esd)
			res += " +ESD"; //ESD
		if (m_optionb)
			res += " +F"; //Forms
		if (m_optionc) res += " +SB"; //StaticBuilder
		
		CString anz;
		anz.Format("%d",m_anzartikel);
		if (m_anzartikel) res += " " + anz; //Anzahlartikel

	}
	if (m_gueltigkeitsdauer) {
		res = "TEST";
	}
	return res;
} 


// return 0  match alles ok
// return 1 OL Projekt mit Standardversion
// return 2 Standardprojekt mit OL Version
// return -1 ungültige Lizenz.
int CUtil::DoesProjectNotMatchLicense(CString dom,CString skey) {

	CUtil::m_isdecode = FALSE; // noch nicht decodiert
	if (!CUtil::Decode(dom,skey)) return -1;
	if (m_ol2) {
#ifdef OL2
			return 0;
#else
			return 1; // OL Projekt mit Standardversion
#endif
	} else {
#ifdef OL2
			return 2; // Standardprojekt mit OL Version
#else
			return 0;
#endif			
	}
	return 0;
}



int CUtil::GetOldLicenseKey(CString dom,CString skey) {
	if (!CUtil::Decode(dom,skey)) return 0;
	return m_old_licensekey;
}

inline BYTE toHex(const BYTE &x)
{
	return x > 9 ? x + 55: x + 48;
}


CString CUtil::URLEncode(CString &sIn) {
    CString sOut;
	
    int k;
    int nLen = sIn.GetLength() + 1;

    register LPBYTE pOutTmp = NULL;
    LPBYTE pOutBuf = NULL;
    register LPBYTE pInTmp = NULL;
    LPBYTE pInBuf =(LPBYTE)sIn.GetBuffer(nLen);
    BYTE b = 0;

    //count not alphanumeric characters
    k = 0;
	
    pInTmp = pInBuf;
    while(*pInTmp)
    {
        if (!isalnum(*pInTmp) && !isalnum(*pInTmp))
            k++;
        pInTmp++;
    }

    //alloc out buffer
    pOutBuf = (LPBYTE)sOut.GetBuffer(nLen  + 2 * k); //new BYTE [nLen  + 3 * k];

    if(pOutBuf)
    {
        pInTmp	= pInBuf;
	pOutTmp = pOutBuf;
		
	// do encoding
	while (*pInTmp)
        {
	    if(isalnum(*pInTmp))
                *pOutTmp++ = *pInTmp;
	    else
		if(*pInTmp == ' ')
		    *pOutTmp++ = '+';
		else
		{
		    *pOutTmp++ = '%';
		    *pOutTmp++ = toHex(*pInTmp>>4);
		    *pOutTmp++ = toHex(*pInTmp%16);
		}
	    pInTmp++;
	}
	
	*pOutTmp = '\0';
	//sOut=pOutBuf;
	//delete [] pOutBuf;
	sOut.ReleaseBuffer();
    }
    sIn.ReleaseBuffer();
    return sOut;
};

// Unterschied zur obigen Version: \r\n etc werden durch + und nicht durch Hex-Wert ersetzt.
CString CUtil::URLEncodeNoWhitespaces(CString sIn)
{
    CString sOut;
	
    const int nLen = sIn.GetLength() + 1;

    register LPBYTE pOutTmp = NULL;
    LPBYTE pOutBuf = NULL;
    register LPBYTE pInTmp = NULL;
    LPBYTE pInBuf =(LPBYTE)sIn.GetBuffer(nLen);
    BYTE b = 0;
	
    //alloc out buffer
    pOutBuf = (LPBYTE)sOut.GetBuffer(nLen  * 3 - 2);//new BYTE [nLen  * 3];

    if(pOutBuf)
    {
        pInTmp	= pInBuf;
	pOutTmp = pOutBuf;
		
	// do encoding
	while (*pInTmp)
	{
	    if(isalnum(*pInTmp))
	        *pOutTmp++ = *pInTmp;
	    else
	        if(isspace(*pInTmp))
		    *pOutTmp++ = '+';
		else
		{
		    *pOutTmp++ = '%';
		    *pOutTmp++ = toHex(*pInTmp>>4);
		    *pOutTmp++ = toHex(*pInTmp%16);
		}
	    pInTmp++;
	}
	*pOutTmp = '\0';
	sOut.ReleaseBuffer();
    }
    sIn.ReleaseBuffer();
    return sOut;
}

CString	CUtil::GetHTMLApplication() {
	if (Cpilotini::GetSPilotProfileString("application","vedit") == "yes")
		return 	((CIstoolApp*) AfxGetApp())->m_ProgDir + "\\vedit.exe";
	else
		return Cpilotini::GetSPilotProfileString("application","html");
}

BOOL CUtil::CheckFileExtension(CString strPathname, CString strExtension /*ohne .*/) {
	CString str = strPathname;
	int pos = str.ReverseFind('.');
	if (pos < 0) return FALSE;

	str.Delete(0, pos+1);
	if (strExtension.CompareNoCase(str) != 0) return FALSE;

	return TRUE;
}

// nicht erlaubte Zeichen in Artikelnumer durch _ ersetzen
// erlaubt ist "A-Za-z0-9_-"
CString CUtil::MakeValidItemId(CString idtext) {
	for (int i = 0; i < idtext.GetLength(); ++i) {
		if  (!isalnum(idtext[i])) {
			if (idtext[i] != '-') {
				if (idtext[i] != '_') {
					idtext.SetAt(i,'_');
				}
			}
		}
	}	
	return idtext;
}

/*-- Ermitteln des Programmverzeichnisses --*/
CString CUtil::GetProgDir()
{
    /* Aus CIstoolApp ausgegliedert, wegen Stammdatenmodul SP-GO */
	char buf[256];
	GetModuleFileName(NULL,buf,255);
	int l = strlen(buf);
    for (int s = l-1; s > 0;  --s) {
		if (buf[s] == '\\') {
			buf[s] = NULL;
			break;
		}
    }
	CString n = buf;
//	AfxMessageBox("GetModuleFileName " + n);
    return buf;

}

#include <process.h>
BOOL CUtil::EditFile(CString strFilename, CString workDir, BOOL bOpenAllTypes)
{
	CString p,a;

	CString app = "";
	BOOL bFoundType = FALSE;

	CString itext = strFilename;
	itext = itext.Right(itext.GetLength() - itext.ReverseFind('.'));
	itext.MakeLower();
	
	if (itext == ".html" ||
		itext == ".htm" ||
		itext == ".xml" ||
		itext == ".dwt" ||
		itext == ".lbi" ||
		itext == ".css" ||
		itext == ".js") 
	{
		app = CUtil::GetHTMLApplication();	
		bFoundType = TRUE;
	} else 
	if (itext == ".jpg" ||
		itext == ".jpeg" ||
		itext == ".gif" ||
		itext == ".png" ||
		itext == ".bmp") 
	{
		app = Cpilotini::GetSPilotProfileString("application","gif");
		bFoundType = TRUE;
	} 
	else 
	if (itext == ".txt" ||
		itext == ".css" ||
		itext == ".ipl" ||
		itext == ".pl" ||
		itext == ".pm" ||
		itext == ".cgi" ||
		itext == ".ilk" ||
		itext == ".ini" ||
		itext == ".csv" ||
		itext == ".dbs") 
	{
		app = Cpilotini::GetSPilotProfileString("application","text");
		bFoundType = TRUE;
	}

	if (!bFoundType) 
	{	// Unbekannter Dateityp
		// Alles unbekannte mit Texteditor öffnen
		if (bOpenAllTypes)
		{
			app = Cpilotini::GetSPilotProfileString("application","text");
		} else 
		{
			AfxMessageBox("Dem Dateityp ist keine Anwendung zugeordnet!");
			return FALSE;
		}
	}

	if (app.IsEmpty()) 
	{	// Keine Anwendung definiert
		AfxMessageBox("Im Hauptmenü unter Bearbeiten | Einstellung können\n Sie eine Anwendung für diese Aufgabe angeben",MB_ICONINFORMATION);	
		return FALSE;
	}
	// wegen Leerzeichen im path
	strFilename = "\"" + strFilename + "\"";
	return StartProgram(app, workDir, strFilename, FALSE, TRUE);
}

BOOL CUtil::StartProgram(CString progPath, CString workDir, CString params, BOOL wait, BOOL bSlashesToBackslashes) {
	STARTUPINFO si;
    PROCESS_INFORMATION *ppi = new PROCESS_INFORMATION;

    ZeroMemory( &si, sizeof(si) );
	si.lpReserved = NULL;
    si.cb = sizeof(si);
	si.dwFlags = STARTF_USESHOWWINDOW;
	si.wShowWindow = SW_SHOW;

	// Kommandozeile bilden
	CString cl = "";
	cl.Format("\"%s\" ", progPath, params);
	// Einige Programme können nicht mit / in Pfadangaben umgehen
	cl.Replace('/', '\\');
	if (bSlashesToBackslashes) params.Replace('/', '\\');
	cl += params;

	// Wenn kein Arbeitsverzeichnis angegeben wird, muss der Parameter == NULL sein!
	LPCTSTR w_dir;
	workDir.IsEmpty() ? w_dir = NULL : w_dir = workDir.GetBuffer();

    // Start the child process. 
	if( !CreateProcess( 
		NULL,    			// No module name (use command line). 
        cl.GetBuffer(),		// Command line. 
        NULL,				// Process handle not inheritable. 
        NULL,				// Thread handle not inheritable. 
        FALSE,				// Set handle inheritance to FALSE. 
		NULL,				// DETACHED_PROCESS, // no console. 
        NULL,				// Use parent’s environment block. 
        w_dir,				// Use parent’s starting directory. 
        &si,				// Pointer to STARTUPINFO structure.
        ppi )				// Pointer to PROCESS_INFORMATION structure.
    ) 
	{
		LPVOID lpMsgBuf;
		if (!FormatMessage( 
			FORMAT_MESSAGE_ALLOCATE_BUFFER | 
			FORMAT_MESSAGE_FROM_SYSTEM | 
			FORMAT_MESSAGE_IGNORE_INSERTS,
			NULL,
			GetLastError(),
			MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT), // Default language
			(LPTSTR) &lpMsgBuf,
			0,
			NULL ))
		{
			// Handle the error.
			return FALSE;
		}

		CString err = (LPTSTR)lpMsgBuf;
		// Display the string.
		//MessageBox( NULL, (LPCTSTR)lpMsgBuf, "Error", MB_OK | MB_ICONINFORMATION );

		AfxMessageBox("CreateProcess failed.\nFehler: " + err);
		return FALSE;
	}
	else {
		if (wait) {
			WaitForSingleObject( ppi->hProcess, INFINITE );

			// Close process and thread handles. 
			/*CloseHandle( ppi->hProcess );
			CloseHandle( ppi->hThread );*/
			//delete ppi;
		}
		return TRUE;
    }
}

BOOL CUtil::StartProgramAndGetSTDOUT(CString progPath, CString &STDOUTBuffer_out, CString workDir, CString params, BOOL bSlashesToBackslashes) {
	HANDLE g_hChildStd_IN_Rd = NULL;
	HANDLE g_hChildStd_IN_Wr = NULL;
	HANDLE g_hChildStd_OUT_Rd = NULL;
	HANDLE g_hChildStd_OUT_Wr = NULL;

	STDOUTBuffer_out = "";

	SECURITY_ATTRIBUTES saAttr; 

	// Set the bInheritHandle flag so pipe handles are inherited. 

	saAttr.nLength = sizeof(SECURITY_ATTRIBUTES); 
	saAttr.bInheritHandle = TRUE; 
	saAttr.lpSecurityDescriptor = NULL; 



	// Create a pipe for the child process's STDOUT. 

	if ( ! CreatePipe(&g_hChildStd_OUT_Rd, &g_hChildStd_OUT_Wr, &saAttr, 0) ) 
		AfxMessageBox(TEXT("StdoutRd CreatePipe")); 

	// Ensure the read handle to the pipe for STDOUT is not inherited.

	if ( ! SetHandleInformation(g_hChildStd_OUT_Rd, HANDLE_FLAG_INHERIT, 0) )
		AfxMessageBox(TEXT("Stdout SetHandleInformation")); 

	// Create a pipe for the child process's STDIN. 

	if (! CreatePipe(&g_hChildStd_IN_Rd, &g_hChildStd_IN_Wr, &saAttr, 0)) 
		AfxMessageBox(TEXT("Stdin CreatePipe")); 

	// Ensure the write handle to the pipe for STDIN is not inherited. 

	if ( ! SetHandleInformation(g_hChildStd_IN_Wr, HANDLE_FLAG_INHERIT, 0) )
		AfxMessageBox(TEXT("Stdin SetHandleInformation")); 


	
	STARTUPINFO si;
    PROCESS_INFORMATION *ppi = new PROCESS_INFORMATION;

    ZeroMemory( &si, sizeof(si) );
	si.lpReserved = NULL;
    si.cb = sizeof(si);
	si.dwFlags = STARTF_USESHOWWINDOW;
	si.wShowWindow = SW_SHOW;

	si.hStdError = g_hChildStd_OUT_Wr;
	si.hStdOutput = g_hChildStd_OUT_Wr;
	si.hStdInput = g_hChildStd_IN_Rd;
	si.dwFlags |= STARTF_USESTDHANDLES;

	// Kommandozeile bilden
	CString cl = "";
	cl.Format("\"%s\" ", progPath, params);
	// Einige Programme können nicht mit / in Pfadangaben umgehen
	cl.Replace('/', '\\');
	if (bSlashesToBackslashes) params.Replace('/', '\\');
	cl += params;

	// Wenn kein Arbeitsverzeichnis angegeben wird, muss der Parameter == NULL sein!
	LPCTSTR w_dir;
	workDir.IsEmpty() ? w_dir = NULL : w_dir = workDir.GetBuffer();

    // Start the child process. 
	if( !CreateProcess( 
		NULL,    			// No module name (use command line). 
        cl.GetBuffer(),		// Command line. 
        NULL,				// Process handle not inheritable. 
        NULL,				// Thread handle not inheritable. 
        TRUE,				// Set handle inheritance to TRUE. 
		NULL,				// DETACHED_PROCESS, // no console. 
        NULL,				// Use parent’s environment block. 
        w_dir,				// Use parent’s starting directory. 
        &si,				// Pointer to STARTUPINFO structure.
        ppi )				// Pointer to PROCESS_INFORMATION structure.
    ) 
	{
		LPVOID lpMsgBuf;
		if (!FormatMessage( 
			FORMAT_MESSAGE_ALLOCATE_BUFFER | 
			FORMAT_MESSAGE_FROM_SYSTEM | 
			FORMAT_MESSAGE_IGNORE_INSERTS,
			NULL,
			GetLastError(),
			MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT), // Default language
			(LPTSTR) &lpMsgBuf,
			0,
			NULL ))
		{
			// Handle the error.
			return FALSE;
		}

		CString err = (LPTSTR)lpMsgBuf;

		err += "\n" + progPath;
		// Display the string.
		//MessageBox( NULL, (LPCTSTR)lpMsgBuf, "Error", MB_OK | MB_ICONINFORMATION );

		AfxMessageBox("CreateProcess failed.\nFehler: " + err);
		return FALSE;
	}
	else {
		
		// Close handles to the child process and its primary thread.
		// Some applications might keep these handles to monitor the status
		// of the child process, for example. 

		CloseHandle(ppi->hProcess);
		CloseHandle(ppi->hThread);

		// Read output from the child process's pipe for STDOUT
		// and write to the parent process's pipe for STDOUT. 
		// Stop when there is no more data. 
		DWORD dwRead; 
		CHAR chBuf[4096]; 
		BOOL bSuccess = FALSE;
		HANDLE hParentStdOut = GetStdHandle(STD_OUTPUT_HANDLE);

		// Close the write end of the pipe before reading from the 
		// read end of the pipe, to control child process execution.
		// The pipe is assumed to have enough buffer space to hold the
		// data the child process has already written to it.

		if (!CloseHandle(g_hChildStd_OUT_Wr)) 
			AfxMessageBox(TEXT("StdOutWr CloseHandle")); 

		CString msg = "";

		for (;;) 
		{ 
			bSuccess = ReadFile( g_hChildStd_OUT_Rd, chBuf, 4096, &dwRead, NULL);
			if( ! bSuccess || dwRead == 0 ) break; 

			//bSuccess = WriteFile(hParentStdOut, chBuf, 
			//                     dwRead, &dwWritten, NULL);



			char cpbuf[4096] = "";

			for (int j = 0; j < (int)dwRead; j++) {
				msg += chBuf[j];
			}

			if (! bSuccess ) break; 
		} 

		STDOUTBuffer_out = msg;

		return TRUE;
    }
}

CFrame* CUtil::GetFrame(int type)
{
	CIstoolDoc* pdoc = ((CIstoolApp*) AfxGetApp())->GetDocument();
	POSITION p = pdoc->myframes.GetHeadPosition();
	while (p) {
		CFrame* f = pdoc->myframes.GetAt(p);
		if (f->GetType() == type) {
			return f;
		}
		pdoc->myframes.GetNext(p);
	}
	return NULL;
}

#include "fileoverwritebox.h"
// Overwritemode: -1 undef ansonsten
// OVERWRITE_YES || OVERWRITE_NO || OVERWRITE_ALL || OVERWRITE_NONE
// TAGFILES_YES
int CUtil::CopyDirRecursive(CString source, CString dest, CString root, BOOL bCopyAll, 
							BOOL* bAskOverwrite, int* overwritemode)
{ 
		
	CFileFind finder;
	int iCount = 0;
	_mkdir(dest);
	BOOL bWorking = finder.FindFile(source + "\\*.*");
	while (bWorking)
	{
		bWorking = finder.FindNextFile();
		CString path=finder.GetFilePath();
		if (finder.IsDirectory() && !finder.IsDots()) {
			CString newdest;
			newdest   = dest + "\\" + finder.GetFileName();
			//_mkdir(newdest); //createdir
			iCount += CopyDirRecursive(path,newdest,root, bCopyAll, bAskOverwrite, overwritemode);
		} else {
			//CopyFile with new date (nur erste Ebene)
			CString filename = dest + "\\" + finder.GetFileName();
		    filename.Replace(root + "\\","");
				
			if (!finder.IsDots())
			{
				CString destfile = dest + "\\" + finder.GetFileName();
				BOOL bCopy = TRUE;
				CFileFind fftemp;
				if (fftemp.FindFile(destfile)) 
				{
					bCopy = FALSE;
					if (*bAskOverwrite && !(
						(*overwritemode & OVERWRITE_ALL) || (*overwritemode & OVERWRITE_NONE))) 
					{
						CFileOverwriteBox box("Datei überschreiben?", "Datei überschreiben?", destfile, overwritemode);
						box.DoModal(); // verändert OVERWRITE
					}
                    if ((*overwritemode & OVERWRITE_ALL) || (*overwritemode & OVERWRITE_YES)) 
						bCopy = TRUE;
					else
						bCopy = FALSE;
				}	
				
				if (bCopy)
				{
					CString destpath = 	dest + "\\" + finder.GetFileName();				
					if (*overwritemode & TAGFILES_YES) {
						CString itext = path.Right(path.GetLength() - path.ReverseFind('.'));
						itext.MakeLower();
						if (itext == ".jpg" ||
							itext == ".jpeg" ||
							itext == ".gif" ||
							itext == ".png" ||
							itext == ".bmp") 
						{
							CopyFileAndTag(path,destpath);
						} else {
							CopyFile(path,destpath,FALSE);
						}
					} else {
						CopyFile(path,destpath,FALSE);
					}
					iCount++;
				}
			} 
		}
	}
	return iCount;
}

void CUtil::CopyFileAndTag(CString s,CString d) {
	CFile sf,df;
	sf.Open(s,CFile::modeRead);
	df.Open(d,CFile::modeWrite | CFile::modeCreate);
	CByteArray	refbuf;
	refbuf.Add(121);
	refbuf.Add(225);
	refbuf.Add(17);
	refbuf.Add(97);
	refbuf.Add(156);
	refbuf.Add(62);
	refbuf.Add(3);
	refbuf.Add(178);

	df.Write(refbuf.GetData(),8); // Tagen
	int count;
	char buffer[4097];
	do {
		count = sf.Read(buffer,4096);
		df.Write(buffer,count);
	} while (count == 4096);


	sf.Close();
	df.Close();
}

int CUtil::PostSQL(CString c,CString *sql, CString *errstr) {
	CString postdata;
	CIstoolDoc* pdoc = ((CIstoolApp*) AfxGetApp())->GetDocument();

	CString gw_db = GetConnectDB(c,pdoc->m_shop.m_destin);
	if (pdoc->m_shop.m_destin)  { //Internet
		CString  ExtServer = Cpilotini::GetProjectProfileString("database","external-server");
		if (ExtServer.GetLength() > 3) {
			gw_db = gw_db + ":" + ExtServer;
		}
	}

	postdata += "gw_sql=" + CUtil::URLEncode(*sql);
	postdata += "&gw_db=" + CUtil::URLEncode(gw_db); // bei Remote mit "mysql:" holen 
	postdata += "&gw_uid=" + CUtil::URLEncode(GetConnectUserId(c,0));
	postdata += "&gw_pass1=" + CUtil::URLEncode(GetConnectPwd(c,0));

	CString doc;
	CString key;
	
	key.Format("%d",CUtil::GetOldLicenseKey(pdoc->m_shop.WebServer,pdoc->m_shop.LicenseKey)/31917);
	
	if (pdoc->m_shop.m_destin) { //Internet
		if (pdoc->m_shop.CgiOnSrvAlias.IsEmpty()) {
			doc = pdoc->m_shop.WebServer + "/"
				+ pdoc->m_shop.CgiOnServer + "/" + CC_iboshop + "?gwsql,"
				+ key;
		} else {
			doc = pdoc->m_shop.WebServer + "/"
				+ pdoc->m_shop.CgiOnSrvAlias + "/" + CC_iboshop + "?gwsql,"
				+ key;
		}
	} else {
		doc = pdoc->m_shop.LocWebServer + "/" + CC_iboshop + "?gwsql," + key;
	}
	if (!doc.Find("https://",0)) { doc.Delete(4,1); } // s aus https entfernen
//	doc ="https://www.ccc.de/";
	CUtilHttp conector(0); // PUT = 0
	int comerr;
	if (comerr = conector.DoRequest(doc,&postdata)) {
		errstr->Append("Verbindungsfehler zum Server");
		return comerr;
	}
	CString result = conector.GetResult();
	CString fullresult = result;

	// Bei mehrzeiligen Rückgaben nur die erste Zeile auswerten
	// Alle weiteren sind zurückgegebene Datensätze!
	int inl = result.Find("\n", 0);
	if (inl > -1) { result = result.Left(inl); }

	int pos = 0;
	CString errcode = GetToken(result,SEP,pos);
	if (pos == -1) { // nicht erwartete Rückgabe
		errstr->Append("Serverfehler:\n" + fullresult);
		return -1;
	}

	CString state = GetToken(result,SEP,pos);
	CString errtext  = GetToken(result,SEP,pos);
	errstr->Append(state + ":" + errtext);
	
	int err = atoi(errcode);  
	if (err == 1062) err = -2; // MYSQL Insert Datensatz schon vorhanden

	return err;
}

BOOL CUtil::HasAccessToCmd(int id) {
	
	typedef struct user_rights_s {
		int id;
		BOOL classpriv[5];
	} user_rights_type;

/*		Benutzerklassen
        admin
        catalog_manager
		order_manager
		general_manager
		soperator
*/

	user_rights_type user_rights[] = {
		// Alle Einstellungen ---			,AD  ,CM   ,OM   ,GM  ,OP
		// Administrator
		{ID_OPTION,							{TRUE,FALSE,FALSE,FALSE,FALSE}},
		{IDM_PROJEKT_LOGO,					{TRUE,FALSE,FALSE,FALSE,FALSE}},
		{ID_BEARBEITEN_EINSTELLUNG,			{TRUE,FALSE,FALSE,FALSE,FALSE}},
		{ID_WEB_EINST,						{TRUE,FALSE,FALSE,FALSE,FALSE}},
		{ID_DATENBANK_OPTIONEN,				{TRUE,FALSE,FALSE,FALSE,FALSE}},
		{IDM_PROJEIGEN,						{TRUE,FALSE,FALSE,FALSE,FALSE}},
		{IDM_DEL_STAT ,						{TRUE,FALSE,FALSE,FALSE,FALSE}},
		{IDM_DEL_ORDER ,					{TRUE,FALSE,FALSE,FALSE,FALSE}},
		{IDM_OD_ALTE_AUFTRAEGE_LOESCHEN,	{TRUE,FALSE,FALSE,FALSE,FALSE}},
		{IDM_DEL_SEARCH,					{TRUE,FALSE,FALSE,FALSE,FALSE}},
		{IDM_DATEI_NEUESLAYOUT ,			{TRUE,FALSE,FALSE,FALSE,FALSE}},
		//Mdulverwaltung
		{43001,								{TRUE,FALSE,FALSE,FALSE,FALSE}},

		// benutzerdefinierte Datenfelder
		{IDM_PROJ_BDD_ARTIKEL ,				{TRUE,FALSE,FALSE,FALSE,FALSE}},
		{IDM_PROJ_BDD_SUBC_ARTIKEL,			{TRUE,FALSE,FALSE,FALSE,FALSE}},
		{IDM_PROJ_BDD_USER,					{TRUE,FALSE,FALSE,FALSE,FALSE}},
		{IDM_PROJ_BDD_AUFTRAG ,				{TRUE,FALSE,FALSE,FALSE,FALSE}},
		{IDM_PROJ_BDD_MERCH ,				{TRUE,FALSE,FALSE,FALSE,FALSE}},

		//import katalog
		{ID_DATEI_IMPORTDATENBANK_IMPORT,	{TRUE,TRUE,FALSE,FALSE,FALSE}},
		{IDM_DATEI_SUBKAT_IMPORT ,			{TRUE,TRUE,FALSE,FALSE,FALSE}},
		{IDM_DATEI_SUBKAT_ALL_IMPORT ,		{TRUE,TRUE,FALSE,FALSE,FALSE}},
		{ID_DATEI_IMPORTTEXTDATEIASSISTENT ,{TRUE,TRUE,FALSE,FALSE,FALSE}},
		{ID_FILE_IMPORT,					{TRUE,TRUE,FALSE,FALSE,FALSE}},

		// Subkatalog Seitenvorlagen aus Verzeichnis
		{ID_SUBKATALOG_TEMPLATES_FROM_DIR,	{TRUE,TRUE,FALSE,FALSE,FALSE}},
		{ID_PROJEKT_BILDVERARBEITUNG,		{TRUE,TRUE,FALSE,FALSE,FALSE}},

		//import kunden und aufträge
		{ID_DATEI_IMPORTDATENBANK_IMPORT_USER ,{TRUE,FALSE,TRUE,FALSE,FALSE}},
		{ID_IMPORTAUSDATENBANK_IMPORTAUFTR ,{TRUE,FALSE,TRUE,FALSE,FALSE}},

		//Projekt
		{ID_PROJ_DARST,					{TRUE,TRUE,FALSE,FALSE,FALSE}},
		{IDM_TABS,						{TRUE,TRUE,FALSE,FALSE,FALSE}},
		{IDM_WAEHRUNG,					{TRUE,TRUE,FALSE,FALSE,FALSE}},
		{IDM_SPRACHE,					{TRUE,TRUE,FALSE,FALSE,FALSE}},
		{ID_INSERTFILE,					{TRUE,TRUE,FALSE,FALSE,FALSE}},
		{IDM_EDITLIST,					{TRUE,TRUE,FALSE,FALSE,FALSE}},
		
		//speichern
		{ID_FILE_SAVE ,						{TRUE,TRUE,TRUE,FALSE,TRUE}},
		{ID_FILE_SAVE_AS ,					{TRUE,TRUE,TRUE,FALSE,TRUE}},

		//replizieren und Datenbank
		{ID_ERSTELLEN_DATENBANK ,			{TRUE,TRUE,FALSE,FALSE,TRUE}},
		{ID_ERSTELLEN_DATENBANK_LOKAL,		{TRUE,TRUE,FALSE,FALSE,TRUE}},
		{ID_SHOPDATEN_EXPORT_AUFTRAG ,		{TRUE,TRUE,FALSE,FALSE,TRUE}},
		{ID_INTERWEBSITE,					{TRUE,TRUE,FALSE,FALSE,TRUE}},

		//download und export
		{ID_SHOPDATEN_EXPORT_AUFTRAG ,		{TRUE,FALSE,TRUE,FALSE,TRUE}},
		{IDM_NEW_STAT ,						{TRUE,FALSE,TRUE,FALSE,TRUE}},

		//Pseudo IDS für Berechtigung zum Speichern
		{IDR_SAVE_CATALOG ,					{TRUE,TRUE,FALSE,FALSE,TRUE}},
		{IDR_SAVE_ORDERS ,					{TRUE,FALSE,TRUE,FALSE,TRUE}},
		{IDR_SAVE_ADMIN ,					{TRUE,FALSE,FALSE,FALSE,FALSE}},




		//letzter Eintrag
		{NULL,{TRUE,TRUE,TRUE,TRUE,TRUE}}
	}; 

	CString Mode = Cpilotini::GetProjectProfileString("multiuser","share");
	if ( Mode != CString("multiuser")) return true;

	int i = 0;
	int groups = CAdmin::GetUserGroups();
	
	while(user_rights[i].id > 0) {
		if (user_rights[i].id == id) {
			int k = 0;
			int grp = groups;
			while (k < 5) {
				if (grp & 1) {
					break;			
				}
				grp = (grp >> 1);
				++k;
			}
			return user_rights[i].classpriv[k];
		}
		++i;
	}	
	return TRUE;
}

// Hilfsfunktion zur Übergabe aller relevanten Daten an ThreadMakeBackup (threadsafe!)
void CUtil::GetThreadMakeBackupData(ThreadMakeBackupData* pOut, BOOL bSaving) {
	//Get Dest Path
	CString project = pISTOOLDOC->m_pathname;
	project.Delete(0, project.ReverseFind('\\') + 1);
	project.Delete(project.GetLength()-4, 4);
	
	CString dest = Cpilotini::GetSPilotProfileString("backup","dir");
	CString subdir = dest + "\\" + project;

	// Falls in spilot.ini noch nichts eingetragen wurde, wird das Backup im Temp-Verz angelegt
	// zB C:\Dokumente und Einstellungen\ahe.SHOPPILOT\Lokale Einstellungen\Temp
	if (!dest.GetLength()) {
		dest = CUtil::GetSystemTempDir();
		Cpilotini::WriteSPilotProfileString("backup","dir",dest);
		Cpilotini::WriteSPilotProfileString("backup","maxbackups",3);
	}

	int nMaxBackups = atoi(Cpilotini::GetSPilotProfileString("backup","maxbackups","3"));

	strncpy_s(pOut->strPathname, pISTOOLDOC->m_pathname, MAX_PATH);
	strncpy_s(pOut->strBackupDir, dest, MAX_PATH);
	strncpy_s(pOut->strBackupSubdir, subdir, MAX_PATH);
	pOut->nMaxBackups = nMaxBackups;
	pOut->bOnSave = bSaving;
}

BOOL CUtil::OpenImportDatabase(CDBDef &database, CString &ConnectStr) {

	// close the database
	if (database.IsOpen())
		database.Close();

	// open the database
	if (ConnectStr.GetLength()) {
		if (CUtil::IsDriverConnect(ConnectStr)) {
		//über Driver Connect gehen
		//z.B. Connect = "DRIVER={Microsoft Access Driver (*.mdb)};DBQ=C:\\test.mdb;FIL=MS Access;MaxBufferSize=2048;PageTimeout=5;";
		// wg. relativen Pfaden ins Projektverz. wechseln
		CString dir;
		CString data = pISTOOLDOC->m_shop.m_Catalog;

		_getcwd(dir.GetBuffer(1024), 1024);
		_chdir(data);

		if (database.Open(NULL,FALSE,TRUE,ConnectStr)) {
//				_chdir(dir);
				return TRUE;
		}
		_chdir(dir);

		} else {
			if (database.Open(ConnectStr,FALSE,TRUE))
				return TRUE;
		}
	}
	// no database name or can't connect to database
	if (database.Open(NULL,FALSE,TRUE)) {
		ConnectStr = database.GetConnectEx();
		return TRUE;
	}
	return FALSE;
}

// CUtilHttp //////////////////////////////////////////////////////////////////////////

CUtilHttp::CUtilHttp(int nMethod) {
	psession =  new CInternetSession(_T("ShopPilot"), nMethod);
	pServer = NULL;
	pFile = NULL;
	Method = nMethod;
	dwHttpRequestFlags = INTERNET_FLAG_EXISTING_CONNECT | INTERNET_FLAG_NO_AUTO_REDIRECT;
	Headers = _T("Accept: text/*\r\nUser-Agent: ShopPilot/1.0 (+http://www.shoppilot.de)\r\n");
}

CUtilHttp::~CUtilHttp() {
	if (psession) delete psession;
}


int CUtilHttp::DoRequest(CString URL, CString *postdata) {

	CString strServerName;
	CString strObject;
	INTERNET_PORT nPort;
	DWORD dwServiceType;

	if (!AfxParseURL(URL, dwServiceType, strServerName, strObject, nPort) || (dwServiceType != INTERNET_SERVICE_HTTP))
	{
		return -1;
	}

	pServer = psession->GetHttpConnection(strServerName,nPort);

    // metod z.B. CHttpConnection::HTTP_VERB_GET = 1
	// CHttpConnection::HTTP_VERB_PUT = 0
	pFile = pServer->OpenRequest(Method, strObject,
		NULL, 1, NULL, NULL, dwHttpRequestFlags);
	pFile->AddRequestHeaders(Headers);
	if (Method == 0) { //PUT
		pFile->SendRequest(NULL,0,postdata->GetBuffer(164000),postdata->GetLength());
	} else {
		pFile->SendRequest();
	}
	DWORD dwRet;
	pFile->QueryInfoStatusCode(dwRet);

	if (dwRet != HTTP_STATUS_OK) return -2;
	TCHAR sz[1024];
	while (pFile->ReadString(sz, 1023))
	{
		 result += (CString) sz;
	}
	return 0;
}

CString CUtilHttp::GetResult() {
	return result;
}

BOOL CUtil::WindowPosStore(CWnd* pWnd, CString strUniqueWindowName) {
	VERIFY(pWnd); 
	VERIFY(strUniqueWindowName.GetLength());

	CRect rect;
	pWnd->GetWindowRect(&rect);

	{
		DWORD testStyle = pWnd->GetStyle();
		if (testStyle & WS_MINIMIZE) {
			// Wenn das Fenster minimiert ist dürfen die Fensterdaten nicht gespeichert werden.
			// Andernfalls tritt ein Fehler beim erneuten Öffnen des Workcenters auf!
			return true;
		}
	}
	
	// Grössenanpassung Hauptfenster
	if (strUniqueWindowName == "main") {
		CRect maxrect;

#ifdef COMPILE_MULTIMON_STUBS
		HMONITOR hMonitor;
		MONITORINFO mi;
		int         w = rect.right  - rect.left;
		int         h = rect.bottom - rect.top;

		#define MONITOR_CENTER     0x0001        // center rect to monitor 
		#define MONITOR_CLIP     0x0000        // clip rect to monitor 
		#define MONITOR_WORKAREA 0x0002        // use monitor work area 
		#define MONITOR_AREA     0x0000        // use monitor entire area

		// 
		// get the nearest monitor to the passed rect. 
		// 
		hMonitor = MonitorFromRect(&rect, MONITOR_DEFAULTTONEAREST);

		// 
		// get the work area or entire monitor rect. 
		// 
		mi.cbSize = sizeof(mi);
		GetMonitorInfo(hMonitor, &mi);

		//if (flags & MONITOR_WORKAREA)
			maxrect = mi.rcWork;
		//else
		//	maxrect = mi.rcMonitor;

		
		{
			rect.left   = max(maxrect.left, min(maxrect.right-w,  rect.left));
			rect.top    = max(maxrect.top,  min(maxrect.bottom-h, rect.top));
			rect.right  = rect.left + w;
			rect.bottom = rect.top  + h;
		}
#else
		// Maximale Grösse des Arbeitsbereiches auslesen
		SystemParametersInfo(SPI_GETWORKAREA, 0, &maxrect, SPIF_SENDCHANGE);

		// Oben Links ausrichten
		if (rect.left < maxrect.left) {
			int diff = maxrect.left - rect.left;
			rect.right += diff;
			rect.left += diff;
		}
		if (rect.top < maxrect.top) {
			int diff = maxrect.top - rect.top;
			rect.bottom += diff;
			rect.top += diff;
		}

		// Unten Rechts ausrichten
		if (rect.right > maxrect.right) rect.right = maxrect.right;
		if (rect.bottom > maxrect.bottom) rect.bottom = maxrect.bottom;
#endif
		CString styles = "";
		styles.Format("%d", pWnd->GetStyle());
		Cpilotini::WriteSPilotProfileString("windowpos", strUniqueWindowName + "_styles", styles);
	}
	
	//TRACE("CUtil::WindowPosSave: %d %d %d %d\n", rect.left, rect.top, rect.Width(), rect.Height());
	Cpilotini::WriteSPilotProfileString("windowpos", strUniqueWindowName + "_x", rect.left);
	Cpilotini::WriteSPilotProfileString("windowpos", strUniqueWindowName + "_y", rect.top);
	Cpilotini::WriteSPilotProfileString("windowpos", strUniqueWindowName + "_dx", rect.Width());
	Cpilotini::WriteSPilotProfileString("windowpos", strUniqueWindowName + "_dy", rect.Height());

	return TRUE;
}

BOOL CUtil::WindowPosRestore(CWnd* pWnd, CString strUniqueWindowName) {
	VERIFY(pWnd); 
	VERIFY(strUniqueWindowName.GetLength());

	CString x = Cpilotini::GetSPilotProfileString("windowpos", strUniqueWindowName + "_x");
	CString y = Cpilotini::GetSPilotProfileString("windowpos", strUniqueWindowName + "_y");
	CString dx = Cpilotini::GetSPilotProfileString("windowpos", strUniqueWindowName + "_dx");
	CString dy = Cpilotini::GetSPilotProfileString("windowpos", strUniqueWindowName + "_dy");
	int iX = atoi(x);
	int iY = atoi(y);
	int idX = atoi(dx);
	int idY = atoi(dy);

	// Grösse wurde noch nicht gespeichert
	if (!idX || !idY) return FALSE;

	CRect rect(iX, iY, iX+idX, iY+idY);
	//TRACE("Restoring to: %d %d %d %d\n", iX, iY, idX, idY);
	pWnd->MoveWindow(&rect,1);

	return TRUE;
}

CString CUtil::GetSystemTempDir() {
	CString dest = "";
	TCHAR path_short[MAX_PATH];
	TCHAR path_long[MAX_PATH];
	
	// Pfad wird in im 8.3-Format zurückgegeben
	int length = GetTempPath(MAX_PATH, path_short);
	if (!length) { /* Fehler */
		LPVOID lpMsgBuf;
		if (!FormatMessage( 
			FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS,
			NULL, GetLastError(), MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT), // Default language
			(LPTSTR) &lpMsgBuf, 0, NULL ))
		{
			// Handle the error.
			return "";
		}

		// Display the string.
		MessageBox( NULL, (LPCTSTR)lpMsgBuf, "Error", MB_OK | MB_ICONINFORMATION );

		// Free the buffer.
		LocalFree( lpMsgBuf );
	}

	// Umwandeln in Langpfad
	length = GetLongPathName(path_short, path_long, MAX_PATH);
	if (!length) { /* Fehler */
		LPVOID lpMsgBuf;
		if (!FormatMessage( 
			FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS,
			NULL, GetLastError(), MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT), // Default language
			(LPTSTR) &lpMsgBuf, 0, NULL ))
		{
			// Handle the error.
			return "";
		}

		// Display the string.
		MessageBox( NULL, (LPCTSTR)lpMsgBuf, "Error", MB_OK | MB_ICONINFORMATION );

		// Free the buffer.
		LocalFree( lpMsgBuf );
	}
	
	dest = CString(path_long);
	dest.TrimRight("\\");
	return dest;
}

int CUtil::split(CString strSeparator, CString strTextToSplit, CStringArray* pOut) {
	ASSERT(pOut);
	pOut->RemoveAll();

	int pos = 0;
	int nElems = 0;
	CString Str = "";
	while (pos > -1) {
		Str = CUtil::GetToken(strTextToSplit, strSeparator, pos); 
		pOut->Add(Str);
		nElems++;
	}
	return nElems;
}

CString CUtil::join(CString strSeparator, CStringArray* pIn) {
	ASSERT(pIn);

	CString strOut = "";
	for (int i = 0; i < pIn->GetCount(); i++) {
		if (i) {
			strOut.Append(strSeparator);
		}
		strOut.Append(pIn->GetAt(i));
	}

	return strOut;
}

void CUtil::dbgDumpArray(CStringArray* pArr) {
	TRACE("--------------------------------------------------------------\n");
	TRACE("-- Dumping array (%p), %d elems\n", pArr, pArr->GetCount());
	TRACE("--------------------------------------------------------------\n");
	for (int i = 0; i < pArr->GetCount(); i++) {
		TRACE("-- %05d: %s\n", i, pArr->GetAt(i));
	}
	TRACE("\n");
}

CString CUtil::GetHTMLBrowser() {

	CString strUserSelectedBrowser = Cpilotini::GetSPilotProfileString("browsers", "browser0");
	if (strUserSelectedBrowser != "") {
		return strUserSelectedBrowser;
	}


	HKEY hParamKey;
	if (RegOpenKeyEx(HKEY_CLASSES_ROOT, 
	   "htmlfile\\shell\\open\\command", 
	   0, 
	   KEY_READ, 
	   &hParamKey) != ERROR_SUCCESS)
	{
		AfxMessageBox("Kein Standard Browser gefunden",MB_ICONEXCLAMATION);
		return "";
	}

    DWORD cb = _MAX_PATH;
    char buffer[_MAX_PATH];
    RegQueryValueEx(hParamKey,"", 0, 0, (LPBYTE) &buffer, &cb);
	RegCloseKey(hParamKey);
//	AfxMessageBox(buffer,MB_ICONEXCLAMATION);
	CString buf;
	buf = buffer;
	int i = 0;
	while (i < buf.GetLength()) {
		if (buf.GetAt(i) == '"') {
			int k = i + 1;
			while (k < buf.GetLength()) {
				if (buf.GetAt(k) == '"') break;
				++k;
			}
			i = k;
			break;
		}
		if (buf.GetAt(i) == ' ') {--i; break;}
		++i;
	}
	CString cmd = buf.Left(i+1);
	cmd.Remove('"');

	return cmd;
}

CString CUtil::ReplaceDBPWD(CString connectstr, char replace) {
	// Passwörter durch * ersetzen
	CString res = connectstr;
	CString connectstr_lc = res.MakeLower();
	
	CStringList passes;
	passes.AddTail("pwd");
	passes.AddTail("pass");
	passes.AddTail("password");
	passes.AddTail("passwort");

	POSITION pos = passes.GetHeadPosition();
	while (pos) {
		CString pass = passes.GetAt(pos);
		int ipos = connectstr_lc.Find(pass);
		if (ipos > -1) {
			ipos += 4;
			while (ipos < res.GetLength()) {
				if (res.GetAt(ipos) != ';') res.SetAt(ipos, replace);
				else break;
				ipos++;
			}		
		}
		passes.GetNext(pos);
	}
	return res;
}

CString CUtil::ProcessFileException(CFileException* pFE) {
	if (!pFE) return "";

	CString msg = "";
	CString strCause = "-unknown-";

	switch (pFE->m_cause) {
	case CFileException::none: { strCause = "No error occurred."; break; }
	case CFileException::genericException: { strCause = "An unspecified error occurred. "; break; }
	case CFileException::fileNotFound: { strCause = "The file could not be located. "; break; }
	case CFileException::badPath: { strCause = "All or part of the path is invalid. "; break; }
	case CFileException::tooManyOpenFiles: { strCause = "The permitted number of open files was exceeded. "; break; }
	case CFileException::accessDenied: { strCause = "The file could not be accessed. "; break; }
	case CFileException::invalidFile: { strCause = "There was an attempt to use an invalid file handle. "; break; }
	case CFileException::removeCurrentDir: { strCause = "The current working directory cannot be removed. "; break; }
	case CFileException::directoryFull: { strCause = "There are no more directory entries. "; break; }
	case CFileException::badSeek: { strCause = "There was an error trying to set the file pointer. "; break; }
	case CFileException::hardIO: { strCause = "There was a hardware error. "; break; }
	case CFileException::sharingViolation: { strCause = "SHARE.EXE was not loaded, or a shared region was locked. "; break; }
	case CFileException::lockViolation: { strCause = "There was an attempt to lock a region that was already locked. "; break; }
	case CFileException::diskFull: { strCause = "The disk is full. "; break; }
	case CFileException::endOfFile: { strCause = "The end of file was reached. "; break; }
	}

	//AfxMessageBox(strCause);

	msg.Format("Fehler beim Zugriff auf die Datei\n\t%s\n\n\tError: %ld\n\tCause: %d\n\tCauseStr: %s\n\n",
		pFE->m_strFileName, pFE->m_lOsError, pFE->m_cause, strCause
	);

	//m_shop.myMsgBox(msg, MB_OK, 1);

	return msg;
}

// Auslesen der Fehler-Texte und -Codes bei Fehlern, die per GetLastError() behandelt werden müssen.
// Beispielsweise: CopyFile()
BOOL CUtil::GetLastError_AsString(DWORD& dwErrorCodeOut, CString& strMsgOut) {
	strMsgOut = "";
	dwErrorCodeOut = ::GetLastError();
	
	if (dwErrorCodeOut) {
		LPVOID lpMsgBuf;
		if (::FormatMessage( 
			FORMAT_MESSAGE_ALLOCATE_BUFFER | 
			FORMAT_MESSAGE_FROM_SYSTEM | 
			FORMAT_MESSAGE_IGNORE_INSERTS,
			NULL,
			dwErrorCodeOut,
			MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT), // Default language
			(LPTSTR) &lpMsgBuf,
			0,
			NULL ))
		{
			strMsgOut = (LPCTSTR)lpMsgBuf;

			// Free the buffer.
			::LocalFree( lpMsgBuf );
			return TRUE;
		}
	}

    return FALSE;
}

BOOL CUtil::IsNewerFile(CString filenameToTest, CString filenameCompareWith) {
	CFileStatus sOld;
	if (!CFile::GetStatus(filenameCompareWith,sOld)) {
		return TRUE;
	}

	CFileStatus sNew;
	if (!CFile::GetStatus(filenameToTest,sNew)) {
		return FALSE;
	}

	return (sNew.m_mtime > sOld.m_mtime);
}

CString CUtil::EncryptUserPassword(CString strPlainTextPW) {
	if (strPlainTextPW == "") { return ""; }
	CString buf = MD5PWD_SALT + strPlainTextPW;
	return CMD5Checksum::GetMD5((BYTE*)buf.GetBuffer(), buf.GetLength());
}

int CUtil::ExecuteCallback(CString strCallbackName) {
	
	if (strCallbackName == "on_after_createdatase" ||
		strCallbackName == "on_after_releasedatabase" ||
		strCallbackName == "on_after_createscripts"
		) {

		bool bLiveview = (bool) !pISTOOLDOC->m_shop.m_destin; //int m_destin;  //0 =lokal, 1 =internet
		CString strDBPrefix = GetTablePrefix(pISTOOLDOC);
		
		CString perl = ((CIstoolApp*)AfxGetApp())->m_ProgDir + "\\..\\perl\\bin\\perl.exe";
		CString perlscript = pISTOOLDOC->m_shop.m_Catalog + "\\project_callbacks\\" + strCallbackName + ".pl";

		if (CUtil::FileExists(perlscript)) {
			// Die Pfade dürfen auch relativ angegeben werden
			// deshalb hier sicherstellen, dass immer die absoluten benutzt werden!
			char dir_abs[MAX_PATH];
			char _perlscript_abs[MAX_PATH];


			LPTSTR pPath;
			GetFullPathName(pISTOOLDOC->m_shop.m_Catalog + "\\project_callbacks", MAX_PATH, dir_abs, &pPath);
			GetFullPathName(perlscript, MAX_PATH, _perlscript_abs, &pPath);
			CString perlscript_abs = _perlscript_abs;
			perlscript_abs = "\"" + perlscript_abs + "\"";


			CString strFileParams = CString(dir_abs) + "\\" + strCallbackName + "_params.txt";

			try
			{
				CStdioFile fileParams(strFileParams, CFile::modeCreate | CFile::modeWrite);

				CString tmpParam = "";
				
				tmpParam.Format("%s=%s\n", "liveview", (bLiveview ? "1" : "0"));
				fileParams.WriteString(tmpParam);
				tmpParam.Format("%s=%s\n", "dbprefix", strDBPrefix);
				fileParams.WriteString(tmpParam);
				

				CString sDBCONNECTSTRING = "";
				int sDBTYPE = 0;
				if (!bLiveview)  { //Internet
					sDBCONNECTSTRING = pISTOOLDOC->m_shop.m_db_name;
					sDBTYPE = pISTOOLDOC->m_shop.db_vend;
				} else {
					sDBCONNECTSTRING = pISTOOLDOC->m_shop.m_loc_db_name;
					sDBTYPE = pISTOOLDOC->m_shop.db_loc_vend;
				}

				tmpParam.Format("%s=%s\n", "dbconnect", GetConnectDB(sDBCONNECTSTRING,!bLiveview));
				fileParams.WriteString(tmpParam);
				tmpParam.Format("%s=%s\n", "dbuser", GetConnectUserId(sDBCONNECTSTRING,sDBTYPE));
				fileParams.WriteString(tmpParam);
				tmpParam.Format("%s=%s\n", "dbpass", GetConnectPwd(sDBCONNECTSTRING,sDBTYPE));
				fileParams.WriteString(tmpParam);


                fileParams.Close();
			}
			catch( CFileException* e )
			{
				CString err;
				err.Format("Fehler: %d",e->m_cause);
				pISTOOLDOC->m_shop.myMsgBox("Fehler beim Erstellen der Parameter-Datei:\n" + strFileParams + "\n" + err,
				MB_ICONEXCLAMATION);
			}

			CUtil::StartProgram(perl, dir_abs, perlscript_abs, TRUE /*auf beenden warten*/);
			return true;
		}

		// !(((CIstoolApp*) AfxGetApp())->AutoFlag)
	} else {
		// Unbekannte Operation
	}

	return false;
}

void CUtil::Sort(CStringArray &arr, bool bCaseSensitive, bool bAscending) {
	int nElems = arr.GetCount();
	if (nElems < 2) return;

	bool bSwapped = true;
	while (bSwapped) {
		bSwapped = false;

		for (int i = 0; i < nElems - 1; i++) {
			CString str1 = arr[i];
			CString str2 = arr[i+1];
			
			if (!bCaseSensitive) {
				str1 = str1.MakeLower();
				str2 = str2.MakeLower();
			}

			if (bAscending) {
				if (str1.Compare(str2) > 0) {
					CString tmp = arr[i];
					arr[i] = arr[i+1];
					arr[i+1] = tmp;
					bSwapped = true;
				}
			} else {
				if (str1.Compare(str2) < 0) {
					CString tmp = arr[i];
					arr[i] = arr[i+1];
					arr[i+1] = tmp;
					bSwapped = true;
				}
			}
		}
	}

	AfxTrace("Sorted Array:\n");
	for (int i = 0; i < nElems; i++) {
		AfxTrace("%05d: %s\n", i, arr[i]);
	}

}

int CUtil::GetBackups(CStringArray& arrOut) {
	int res = 0;

	arrOut.RemoveAll();

	ThreadMakeBackupData *data = new ThreadMakeBackupData;
	CUtil::GetThreadMakeBackupData(data);

	CFileFind ff;
	BOOL bWorking = ff.FindFile(CString(data->strBackupSubdir) + "\\*");
	while (bWorking) {
		bWorking = ff.FindNextFile();
		CString file = ff.GetFileName();
		CString path = ff.GetFilePath();
		if (CRegex::Match(file, "^(\\d+)-(\\d+)-(\\d+)--(\\d+)-(\\d+)-(\\d+)$")) {
			arrOut.Add(path);
			res++;
		}
	}

	// Aufsteigend sortieren
	CUtil::Sort(arrOut);

	return res;
}