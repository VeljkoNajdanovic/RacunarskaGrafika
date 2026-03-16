
// PripremaView.h : interface of the CPripremaView class
//

#pragma once


class CPripremaView : public CView
{
private:
	CButton m_btnToggleGrid;
	//bool m_showGrid = true; // da se ukljuci ili iskljuci mreza
protected: // create from serialization only
	CPripremaView() noexcept;
	DECLARE_DYNCREATE(CPripremaView)

// Attributes
public:
	CPripremaDoc* GetDocument() const;

// Operations
public:
	BOOL m_showGrid;
// Overrides
public:
	
	void DrawRegularPolygon(CDC* pDC, int centerX, int centerY, int radius, int numSides, double rotationAngle);
	virtual void OnDraw(CDC* pDC);  // overridden to draw this view
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
	//virtual void OnInitialUpdate();
protected:
	virtual BOOL OnPreparePrinting(CPrintInfo* pInfo);
	virtual void OnBeginPrinting(CDC* pDC, CPrintInfo* pInfo);
	virtual void OnEndPrinting(CDC* pDC, CPrintInfo* pInfo);

// Implementation
public:
	virtual ~CPripremaView();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:

// Generated message map functions
protected:
	//afx_msg void OnToggleGrid();
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
};

#ifndef _DEBUG  // debug version in PripremaView.cpp
inline CPripremaDoc* CPripremaView::GetDocument() const
   { return reinterpret_cast<CPripremaDoc*>(m_pDocument); }
#endif

