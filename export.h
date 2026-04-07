class ExportDialog
{
public:

	friend BOOL CALLBACK exportProc(HWND, UINT, WPARAM, LPARAM);

	ExportDialog(void);

	bool show(char*, char*, int*, bool = false);

private:

	char filename[1024];
	int fileType;
	char dialogTitle[256];
	bool returnValue;
	bool isInit;
	bool m_allowBin;

	void browse(void);
	void changeFileExtension(void);
	void changeFileType(char*);
	void getFileType(void);
	void init(HWND);
	void returnOK(HWND);

	BOOL exportProc(HWND, UINT, WPARAM, LPARAM);
};

extern ExportDialog exportDialog;

BOOL CALLBACK exportProc(HWND, UINT, WPARAM, LPARAM);

