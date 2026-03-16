
// 2021septView.h : interface of the CMy2021septView class
//
#include "DImage.h"
#pragma once


class CMy2021septView : public CView
{
protected: // create from serialization only
	CMy2021septView() noexcept;
	DECLARE_DYNCREATE(CMy2021septView)

// Attributes
public:
	CMy2021septDoc* GetDocument() const;

// Operations
public:

// Overrides
public:
	virtual void OnDraw(CDC* pDC);  // overridden to draw this view
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);

	void DrawTriangle(CDC* pDC, int side, int alpha, COLORREF clrFill, COLORREF clrLine);
	void DrawPart(CDC* pDC, int side, int alpha, COLORREF arClrFill, COLORREF clrLine);
	void DrawParsol(CDC* pDC, int side, int nElem, bool bArc, COLORREF *arClrFill, COLORREF clrLine);
	void DrawSunbed(CDC* pDC, int size, int nElem, bool bArc, COLORREF* arClrFill, COLORREF clrLine);
	void DrawSunbeds(CDC* pDC, int size, int nElem, COLORREF* arClrFill, COLORREF clrLine, bool** arArc, int n, CPoint ptStart);
	void SaveDC(CDC* pDC, CRect rcDC, CRect rcBmp, CString sFile);
protected:
	virtual BOOL OnPreparePrinting(CPrintInfo* pInfo);
	virtual void OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo);
	virtual void OnEndPrinting(CDC* pDC, CPrintInfo* pInfo);

// Implementation
public:
	virtual ~CMy2021septView();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:

// Generated message map functions
protected:
	afx_msg void OnFilePrintPreview();
	afx_msg void OnRButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnContextMenu(CWnd* pWnd, CPoint point);
	DECLARE_MESSAGE_MAP()
};

#ifndef _DEBUG  // debug version in 2021septView.cpp
inline CMy2021septDoc* CMy2021septView::GetDocument() const
   { return reinterpret_cast<CMy2021septDoc*>(m_pDocument); }
#endif

