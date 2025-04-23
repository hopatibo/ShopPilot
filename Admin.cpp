// Admin.cpp: Implementierung der Klasse CAdmin.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "stdafx.h"
#include "Istool.h"
#include "Admin.h"
#include "spadmin/admuser.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Konstruktion/Destruktion
//////////////////////////////////////////////////////////////////////

CAdmin::CAdmin()
{
	LockFile = "";
	LockFileChanged = FALSE;
}

CAdmin::~CAdmin()
{
	UnRegisterUser();
}


BOOL CAdmin::RegisterUser()
{
	CFile *pOpenLockFile;
	pOpenLockFile = NULL;
	CFile *pPriviligeFile;
	CString filename = ProjectDir + PRIVFILE;
// open privileges
	TRY
	{
	    pPriviligeFile = new CFile(filename,CFile::modeRead);
	}
	CATCH( CFileException, fe ) {
		AfxMessageBox(
				"Kein Zugriff\n" + 
				filename + " kann nicht geöffnet werden");
		return FALSE;
	}
	END_CATCH

	CArchive ar(pPriviligeFile,CArchive::load);
	users.RemoveAll();
	users.Serialize(ar);
	pPriviligeFile->Close();

	if (LockFileChanged) { //User aus altem File austragen
		UnRegisterUser();
	}
retry:
	TRY
	{
	pOpenLockFile = new CFile(LockFile,
		CFile::modeCreate | CFile::modeNoTruncate | CFile::modeReadWrite | CFile::shareExclusive);
		CString username = getenv("USERNAME");
		CString computername = getenv("COMPUTERNAME");
		pOpenLockFile->SeekToEnd();
		userstring = username + "@" + computername + "\r\n";
		pOpenLockFile->Write(userstring,userstring.GetLength());
		pOpenLockFile->Close();
		delete pOpenLockFile;
	}
	CATCH( CFileException, fe )
	{
		if ((fe->m_cause = 11) && (fe->m_lOsError == 32))
			if (IDRETRY  == AfxMessageBox(
				"Zugriffskonflikt:\nDie Locking-Datei " + 
				LockFile +
				"\nist bereits durch einen anderen Benutzer geöffnet oder\n" +
				"ShopPilot konnte nicht regulär beendet werden.",MB_RETRYCANCEL)
				)
				goto retry;
		if (pOpenLockFile) {
			pOpenLockFile->Close();
			delete pOpenLockFile;
		}
		return FALSE;
	}
	END_CATCH
	return TRUE;
}

BOOL CAdmin::UnRegisterUser()
{
	CFile *pOpenLockFile;
	CString filename;
	pOpenLockFile = NULL;
	
	//  kein Eintrag
	if(userstring.IsEmpty()) return TRUE;
	
	if (LockFileChanged) { //User aus altem File austragen
		filename = OldLockFile;
	} else {
		filename = LockFile;
	}

	pOpenLockFile = new CFile(filename,
		CFile::modeNoTruncate | CFile::modeReadWrite | CFile::shareExclusive);

	char buffer[2048];
	int len = pOpenLockFile->Read(buffer,2047);
	
	CString username = getenv("USERNAME");
	CString computername = getenv("COMPUTERNAME");
	
	buffer[len] = 0;
	CString buf(buffer);
	len = 0;
	pOpenLockFile->SeekToBegin();

	int pos;
	while( (pos = buf.Find("\r\n")) >= 0) {
		CString line = buf.Left(pos);
		buf = buf.Right(buf.GetLength() - pos - 2);
		if (!(line == username + "@" + computername)) {
			pOpenLockFile->Write(line + "\r\n",line.GetLength()+2);
			len += line.GetLength()+2;
		}
	}
	pOpenLockFile->SetLength(len);
	pOpenLockFile->Close();
	OldLockFile ="";
	LockFileChanged = FALSE;

	return TRUE;
}


BOOL CAdmin::OperationAllowed(privclass op) {
	return TRUE;	
};


BOOL CAdmin::ExclusiveOpenAllowed()
{
	CFile *pOpenLockFile;
	CString filename;
	pOpenLockFile = NULL;

	if (LockFileChanged) { //User aus altem File austragen
		UnRegisterUser();
	}

	filename = LockFile;
	BOOL LockedByOther = FALSE; 
	CString line;

retry:
	TRY
	{
		pOpenLockFile = new CFile(LockFile,
			CFile::modeCreate | CFile::modeNoTruncate | CFile::modeReadWrite | CFile::shareExclusive);
		if (pOpenLockFile->GetLength() == 0) {
				CString username = getenv("USERNAME");
				CString computername = getenv("COMPUTERNAME");
				userstring = username + "@" + computername + "\r\n";
				pOpenLockFile->Write(userstring,userstring.GetLength());
		} else {
			LockedByOther = TRUE;
			char buffer[2048];
			int len = pOpenLockFile->Read(buffer,2047);
			buffer[len] = 0;
			CString buf(buffer);
			len = 0;
			int pos;
			if ( (pos = buf.Find("\r\n")) >= 0) {
				line = buf.Left(pos);
			}
		}
	}
	CATCH( CFileException, fe )
	{
	if ((fe->m_cause = 11) && (fe->m_lOsError == 32)) {
		// nicht, wenn auto Betrieb
		if (! ((CIstoolApp*) AfxGetApp())->AutoFlag ) {
			if (IDRETRY  == AfxMessageBox(
					"Zugriffskonflikt:\nDie Locking-Datei " + 
					LockFile +
					"\nist bereits durch einen anderen Benutzer geöffnet oder\n" +
					"ShopPilot konnte nicht regulär beendet werden.",MB_RETRYCANCEL)
					)
					goto retry;
			}
		}
		return FALSE;
	}
	END_CATCH
		
	pOpenLockFile->Close(); 
	delete pOpenLockFile;

	if (LockedByOther && !((CIstoolApp*) AfxGetApp())->AutoFlag )
		AfxMessageBox((CString) "Sie haben keinen Zugriff:\n" +
					  "Die Projektdatei ist derzeit durch\n" +
 		               line + " belegt\n");

	return !LockedByOther;
}

// ermittelt pfad des lockfiles aus pfad des dokuments
// und gibt Dokumentdir zurück 
CString CAdmin::GetFilenames(CString PathName) {
	char buf[256];
	CString name;
	BOOL nameflag=FALSE;

	strcpy(buf,PathName);
	int l = strlen(buf);
	for (int s = l-1; s > 0;  --s) {
		if (buf[s] == '\\') {
			buf[s] = NULL;
			break;
		}
		if (nameflag) name = buf[s] + name;
		if (buf[s] =='.') nameflag = TRUE;
	}
	CString NewLockFile = (CString) buf + "\\" + name + ".ilk"; 
	if (!LockFile.IsEmpty() && (NewLockFile != LockFile)) {
		LockFileChanged = TRUE;
		OldLockFile = LockFile;
	} else {
		LockFileChanged = FALSE;
	}
	LockFile = NewLockFile;
	ProjectDir = buf;
	return buf;
}

