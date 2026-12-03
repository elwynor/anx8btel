/* Build 26.10.19.1 10:50PM */
/*****************************************************************************
 *   E8_TLC.CPP                    8Ball for Teleconference - the link to    *
 *                                 the Teleconference engine (GALTELE.DLL)   *
 *                                                                           *
 *   Copyright (C) 2026 Elwynor Technologies.                                *
 *                                                                           *
 *   See E8_TLC.H for why the functions are found by name at start-up.       *
 *                                                                           *
 *   Licensed under the GNU Affero General Public License v3.0.              *
 *****************************************************************************/

#ifdef __BORLANDC__                  /* Worldgroup 3.2                       */
#include <windows.h>                 /* LoadLibrary and GetProcAddress       */
#endif
#include "E8_TLC.H"

/* Function shapes, copied from TLCAPIC.H.  The engine exports them as C    */
/* (cdecl) functions with a leading underscore on the name.                 */
typedef VOID        (*PINIT)(VOID);
typedef GBOOL       (*PCMDREG)(LPCMDSTRUCT st);
typedef GBOOL       (*PUSRSEND)(const CHAR *userid, const CHAR *from,
                                const CHAR *to, const CHAR *pMsg, SHORT fType,
                                SHORT iMsgNum, const CHAR *ptr1,
                                const CHAR *ptr2, const CHAR *ptr3);
typedef GBOOL       (*PCHNSENDB)(const CHAR *channel, const CHAR *from,
                                 const CHAR *to, const CHAR *pMsg,
                                 SHORT fType, SHORT iMsgNum, const CHAR *ptr1,
                                 const CHAR *ptr2, const CHAR *ptr3,
                                 const CHAR *not1, const CHAR *not2);

static PINIT     pinit = NULL;
static PCMDREG   pcmdreg = NULL;
static PUSRSEND  pusrsend = NULL;
static PCHNSENDB pchnsendb = NULL;
static HMCVFILE *pmsgtlc = NULL;     /* GALTELE.MCV, as the engine has it    */
static CHAR      bnderr[80] = "";

static FARPROC
find(HMODULE h, const CHAR *name)    /* one export, noting a missing one     */
{
FARPROC p = GetProcAddress(h, name);

     if (p == NULL && bnderr[0] == '\0') {
          sprintf(bnderr, "GALTELE.DLL has no %.55s", name);
     }
     return(p);
}

GBOOL
e8tlc_bind(VOID)
{
HMODULE h;

     bnderr[0] = '\0';
     /* LoadLibrary returns the copy the board already loaded, or loads it  */
     /* from the BBS folder (the working directory at start-up).            */
     if ((h = LoadLibraryA("GALTELE.DLL")) == NULL) {
          stzcpy(bnderr, "GALTELE.DLL (Teleconference) not found",
                 sizeof(bnderr));
          return(FALSE);
     }
     pinit = (PINIT)find(h, "_init__galtele");
     pcmdreg = (PCMDREG)find(h, "_tlcCommandRegister");
     pusrsend = (PUSRSEND)find(h, "_tlcUserSendText");
     pchnsendb = (PCHNSENDB)find(h, "_tlcChannelPublicSendBut");
     pmsgtlc = (HMCVFILE *)find(h, "_msgTlc");
     if (bnderr[0] != '\0') {
          return(FALSE);
     }
     return(TRUE);
}

VOID
e8tlc_init(VOID)
{
     /* Make sure the engine is set up before we use it.  It only runs once */
     /* (TLC.CPP init__galtele, guarded by "isinit"), so this is a no-op    */
     /* when the board has already started Teleconference.  The WorldLink   */
     /* Teleconference add-on does the same thing.                          */
     if (pinit != NULL) {
          pinit();
     }
}

const CHAR *
e8tlc_error(VOID)
{
     return(bnderr);
}

GBOOL
e8tlc_register(LPCMDSTRUCT cmd)
{
     return(pcmdreg != NULL && pcmdreg(cmd));
}

GBOOL
e8tlc_chansendbut(const CHAR *channel, const CHAR *from, const CHAR *text,
                  SHORT type, const CHAR *notuser)
{
GBOOL ok;

     if (pchnsendb == NULL || pmsgtlc == NULL) {
          return(FALSE);
     }
     /* The engine words each line with prfmsg() from whichever message     */
     /* file is current, so its own must be selected while it sends.        */
     /* Message number 0 means "use the Teleconference's own wording".  Any */
     /* other number would be looked up in the RECEIVING board's           */
     /* GALTELE.MSG, which is different on every board.                     */
     setmbk(*pmsgtlc);
     ok = pchnsendb(channel, from, NULL, text, type, 0, NULL, NULL, NULL,
                      notuser, NULL);
     rstmbk();
     return(ok);
}

GBOOL
e8tlc_usersend(const CHAR *userid, const CHAR *from, const CHAR *text,
               SHORT type)
{
GBOOL ok;

     if (pusrsend == NULL || pmsgtlc == NULL) {
          return(FALSE);
     }
     setmbk(*pmsgtlc);
     ok = pusrsend(userid, from, NULL, text, type, 0, NULL, NULL, NULL);
     rstmbk();
     return(ok);
}
