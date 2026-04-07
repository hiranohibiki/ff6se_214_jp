class ChoiceDialog
{
public:

	friend BOOL CALLBACK choiceProc(HWND, UINT, WPARAM, LPARAM);

	int show(char*, char*, char*, char* = NULL);

private:

	void init(HWND);
	void returnOK(HWND);

	char title[256];
	char choice[3][256];

	BOOL choiceProc(HWND, UINT, WPARAM, LPARAM);
};

BOOL CALLBACK choiceProc(HWND, UINT, WPARAM, LPARAM);

extern ChoiceDialog choiceDialog;

