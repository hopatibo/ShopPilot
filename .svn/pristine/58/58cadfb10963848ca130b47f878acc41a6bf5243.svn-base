#pragma once

class CIstoolDoc;

class CParsedFilepath {
public:
	CParsedFilepath() {
		strName = "";
		strExt = "";
		strPathtofile = "";
		strRelPathtofile = "";
		strRelPathtofileHtml = "";
		strAbsFilePath = "";
		bIsAbsolutePath = false;
		bIsInCatdir = false;
	}
	CString strName;
	CString strExt;
	CString strPathtofile;
	CString strRelPathtofile;
	CString strRelPathtofileHtml;
	CString strAbsFilePath;
	bool bIsAbsolutePath;
	bool bIsInCatdir;
};

class CUtilImage
{
public:
	CUtilImage(void);
	~CUtilImage(void);

	static const enum ScaleResult { resError, resWarning, resOk, resNone, resDeleted };
	static const enum Position { 
		topleft, topcenter, topright, 
		middleleft, middlecenter, middleright,
		bottomleft, bottomcenter, bottomright
	};

	static bool parseFilepath(CString filepath, CString catdir, CParsedFilepath &out);

	static ScaleResult copyResized(
		CString fileIn, 
		CString fileOut, 
		unsigned int width,
		unsigned int height,
		CIstoolDoc* pDoc,
		CStringList *pErrorsOut = NULL,
		CString fileBranding = "",
		int nBrandingTransparency = 0,
		Position brandingPosition = Position::middlecenter,
		int crBackground = -1
	);

	static int getType(CString filename);

	static BOOL cr2RGB(COLORREF crColor, BYTE& byteRedOut, BYTE& byteGreenOut, BYTE& byteBlueOut);
	static BOOL cr2RGB(COLORREF crColor, int& nRedOut, int& nGreenOut, int& nBlueOut);
	static CString cr2HexCode(COLORREF crColor);

};
