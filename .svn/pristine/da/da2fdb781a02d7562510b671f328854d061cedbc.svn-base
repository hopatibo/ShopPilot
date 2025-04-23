// FileDialogImg.cpp: Implementierung der Klasse CFileDialogImg.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "stdafx.h"
#include "FileDialogs.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Konstruktion/Destruktion
//////////////////////////////////////////////////////////////////////
#include "FilePreviewDialog.h"
#include "Util.h"

CFileDialogs::CFileDialogs()
{

}

CFileDialogs::~CFileDialogs()
{

}

void CFileDialogs::DoDlgImg(CString root,CString *file, CString strTitle)
{
	char *filter ="Alle Bilder (*.gif;*.jpg;*.jepg;*.png) |*.gif; *.jpg; *.jepg; *.png|compuserve Bitmap (*.gif)|*.gif|JEPG Bilddatei (*.jpg;*.jepg)|*.jpg; *.jepg|Portable Network Graphic (*.png)|*.png|Alle Dateien (*.*)|*.*||";
	CFilePreviewDialog fd(TRUE,NULL,NULL,OFN_HIDEREADONLY | OFN_FILEMUSTEXIST,filter);

	CString inidir;

	CString dir=CUtil::GetDir(*file);
	if ((file->IsEmpty()) || (dir.IsEmpty())) {
		if (!CUtil::file_dialog_last_img_dir.IsEmpty()) {
			fd.m_ofn.lpstrInitialDir = CUtil::file_dialog_last_img_dir.GetBuffer(1024);
		} else {
			fd.m_ofn.lpstrInitialDir = root.GetBuffer(1024);
		}
	} else {
		inidir = root + "\\" + dir;
		fd.m_ofn.lpstrInitialDir = inidir.GetBuffer(1024); 
	}
	fd.initalfile = root + "/" + *file;

	if (strTitle != "") fd.m_pOFN->lpstrTitle = strTitle;

	if (fd.DoModal() == IDOK) {
		*file=CUtil::xGetFile(fd.GetPathName(),root);
		CString projektdir = file->Left(file->ReverseFind('/'));
		CUtil::file_dialog_last_img_dir = root + "/" +  projektdir;
	}
}

void CFileDialogs::DoDlgHTML(CString root,CString *file)
{
	char *filter ="HTML Datei (*.html,*.htm)|*.htm;*.html|Alle Dateien (*.*)|*.*||";
	CFilePreviewDialog fd(TRUE,NULL,NULL,OFN_HIDEREADONLY | OFN_FILEMUSTEXIST,filter);

	CString inidir;

	CString dir=CUtil::GetDir(*file);
	if ((file->IsEmpty()) || (dir.IsEmpty())) {
		if (!CUtil::file_dialog_last_img_dir.IsEmpty()) {
			fd.m_ofn.lpstrInitialDir = CUtil::file_dialog_last_html_dir.GetBuffer(1024);
		} else {
			fd.m_ofn.lpstrInitialDir = root.GetBuffer(1024);
		}
	} else {
		inidir = root + "\\" + dir;
		fd.m_ofn.lpstrInitialDir = inidir.GetBuffer(1024); 
	}
	fd.initalfile = root + "/" + *file;

	if (fd.DoModal() == IDOK) {
		*file=CUtil::xGetFile(fd.GetPathName(),root);
		CString projektdir = file->Left(file->ReverseFind('/'));
		CUtil::file_dialog_last_img_dir = root + "/" +  projektdir;
	}
}


void CFileDialogs::DoDlgSQL(CString root,CString *file)
{
	char *filter ="SQL Datei (*.sql)|*.sql;|Alle Dateien (*.*)|*.*||";
	CFilePreviewDialog fd(TRUE,NULL,NULL,OFN_HIDEREADONLY | OFN_FILEMUSTEXIST,filter);

	CString inidir;

	CString dir=CUtil::GetDir(*file);
	if ((file->IsEmpty()) || (dir.IsEmpty())) {
		fd.m_ofn.lpstrInitialDir = root.GetBuffer(1024);
	} else {
		inidir = root + "\\" + dir;
		fd.m_ofn.lpstrInitialDir = inidir.GetBuffer(1024); 
	}
	fd.initalfile = root + "/" + *file;

	if (fd.DoModal() == IDOK)
		*file=CUtil::xGetFile(fd.GetPathName(),root);
}


void CFileDialogs::DoDlgHTML_XML(CString root,CString *file)
{
	char *filter ="HTML Datei (*.html,*.htm)|*.htm;*.html|XML-Datei (*.xml)|*.xml|Alle Dateien (*.*)|*.*||";

	CFilePreviewDialog fd(TRUE,NULL,NULL,OFN_HIDEREADONLY | OFN_FILEMUSTEXIST,filter);

	CString inidir;

	CString dir=CUtil::GetDir(*file);
	if ((file->IsEmpty()) || (dir.IsEmpty())) {
		fd.m_ofn.lpstrInitialDir = root.GetBuffer(1024);
	} else {
		inidir = root + "\\" + dir;
		fd.m_ofn.lpstrInitialDir = inidir.GetBuffer(1024); 
	}
	fd.initalfile = root + "/" + *file;

	if (fd.DoModal() == IDOK)
		*file=CUtil::xGetFile(fd.GetPathName(),root);
}

void CFileDialogs::DoDlgText(CString root,CString *file)
{
	char *filter ="Mail-Vorlage (*.txt)|*.txt|Alle Dateien (*.*)|*.*||";
	CFilePreviewDialog fd(TRUE,NULL,NULL,OFN_HIDEREADONLY | OFN_FILEMUSTEXIST,filter);

	CString inidir;

	CString dir=CUtil::GetDir(*file);
	if ((file->IsEmpty()) || (dir.IsEmpty())) {
		fd.m_ofn.lpstrInitialDir = root.GetBuffer(1024);
	} else {
		inidir = root + "\\" + dir;
		fd.m_ofn.lpstrInitialDir = inidir.GetBuffer(1024); 
	}
	fd.initalfile = root + "/" + *file;

	if (fd.DoModal() == IDOK)
		*file=CUtil::xGetFile(fd.GetPathName(),root);

}

void CFileDialogs::DoDlgMedia(CString root,CString *file)
{
	char *filter ="Alle Dateien (*.*)|*.*||";
	CFilePreviewDialog fd(TRUE,NULL,NULL,OFN_HIDEREADONLY | OFN_FILEMUSTEXIST,filter);

	CString inidir;

	CString dir=CUtil::GetDir(*file);
	if ((file->IsEmpty()) || (dir.IsEmpty())) {
		fd.m_ofn.lpstrInitialDir = root.GetBuffer(1024);
	} else {
		inidir = root + "\\" + dir;
		fd.m_ofn.lpstrInitialDir = inidir.GetBuffer(1024); 
	}
	fd.initalfile = root + "/" + *file;

	if (fd.DoModal() == IDOK)
		*file=CUtil::xGetFile(fd.GetPathName(),root);

}


void CFileDialogs::DoDlgMdb(CString root,CString *file)
{
	char *filter ="Mdb-Datei (Access) (*.mdb)|*.mdb||";
	CFileDialog fd(TRUE,NULL,NULL,OFN_HIDEREADONLY | OFN_FILEMUSTEXIST,filter);

	CString inidir;

	CString dir=CUtil::GetDir(*file);
	if ((file->IsEmpty()) || (dir.IsEmpty())) {
		fd.m_ofn.lpstrInitialDir = root.GetBuffer(1024);
	} else {
		inidir = root + "\\" + dir;
		fd.m_ofn.lpstrInitialDir = inidir.GetBuffer(1024); 
	}

	if (fd.DoModal() == IDOK)
		*file=CUtil::xGetFile(fd.GetPathName(),root);
}


void CFileDialogs::DoDlgColor(CString *color) {
	CColorDialog dlgColor(0);
	if (dlgColor.DoModal() == IDOK) {
		int c = dlgColor.GetColor();
		int b =  c/(256*256);
		int g =  (c/256)%256;
		int r =  c%256;
		color->Format("#%.2X%.2X%.2X",r,g,b);
	}
}

void CFileDialogs::DoDlgCss(CString root,CString *file)
{
	char *filter ="CSS-Stylesheet (*.css)|*.css|";
	CFileDialog fd(TRUE,NULL,NULL,OFN_HIDEREADONLY | OFN_FILEMUSTEXIST,filter);

	CString inidir;

	CString dir=CUtil::GetDir(*file);
	if ((file->IsEmpty()) || (dir.IsEmpty())) {
		fd.m_ofn.lpstrInitialDir = root.GetBuffer(1024);
	} else {
		inidir = root + "\\" + dir;
		fd.m_ofn.lpstrInitialDir = inidir.GetBuffer(1024); 
	}
	//fd.initalfile = root + "/" + *file;

	if (fd.DoModal() == IDOK)
		*file=CUtil::xGetFile(fd.GetPathName(),root);

}
