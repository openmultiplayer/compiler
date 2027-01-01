/*  Pawn compiler  - maintenance of various lists
 *
 *  o  Name list (aliases)
 *  o  Include path list
 *  o  Macro definitions (text substitutions)
 *  o  Documentation tags and automatic listings
 *  o  Debug strings
 *
 *  Copyright (c) ITB CompuPhase, 2001-2006
 *
 *  This software is provided "as-is", without any express or implied warranty.
 *  In no event will the authors be held liable for any damages arising from
 *  the use of this software.
 *
 *  Permission is granted to anyone to use this software for any purpose,
 *  including commercial applications, and to alter it and redistribute it
 *  freely, subject to the following restrictions:
 *
 *  1.  The origin of this software must not be misrepresented; you must not
 *      claim that you wrote the original software. If you use this software in
 *      a product, an acknowledgment in the product documentation would be
 *      appreciated but is not required.
 *  2.  Altered source versions must be plainly marked as such, and must not be
 *      misrepresented as being the original software.
 *  3.  This notice may not be removed or altered from any source distribution.
 *
 *  Version: $Id: sclist.c 3660 2006-11-05 13:05:09Z thiadmer $
 */

#include <assert.h>
#include <limits.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include "sc.h"

#if defined FORTIFY
  #include <alloc/fortify.h>
#endif

#if defined __WIN32__ || defined _WIN32 || defined _Windows
  #if !defined S_ISDIR
    #define S_ISDIR(m) (((m) & _S_IFDIR) == _S_IFDIR)
  #endif
#endif

/* a "private" implementation of strdup(), so that porting
 * to other memory allocators becomes easier.
 * By S�ren Hannibal.
 */
SC_FUNC char* duplicatestring(const char* sourcestring)
{
  char* result=(char*)malloc(strlen(sourcestring)+1);
  if (result!=NULL)
    strcpy(result,sourcestring);
  return result;
}


static stringpair *insert_stringpair(stringpair *root,char *first,char *second,int matchlength)
{
  stringpair *cur,*pred;

  assert(root!=NULL);
  assert(first!=NULL);
  assert(second!=NULL);
  /* create a new node, and check whether all is okay */
  if ((cur=(stringpair*)malloc(sizeof(stringpair)))==NULL)
    return NULL;
  cur->first=duplicatestring(first);
  cur->second=duplicatestring(second);
  cur->matchlength=matchlength;
  if (cur->first==NULL || cur->second==NULL) {
    free(cur->first);
    free(cur->second);
    free(cur);
    return NULL;
  } /* if */
  /* link the node to the tree, find the position */
  for (pred=root; pred->next!=NULL && strcmp(pred->next->first,first)<0; pred=pred->next)
    /* nothing */;
  cur->next=pred->next;
  pred->next=cur;
  return cur;
}

static void delete_stringpairtable(stringpair *root)
{
  stringpair *cur, *next;

  assert(root!=NULL);
  cur=root->next;
  while (cur!=NULL) {
    next=cur->next;
    assert(cur->first!=NULL);
    assert(cur->second!=NULL);
    free(cur->first);
    free(cur->second);
    free(cur);
    cur=next;
  } /* while */
  memset(root,0,sizeof(stringpair));
}

static stringpair *find_stringpair(stringpair *cur,char *first,int matchlength)
{
  int result=0;

  assert(matchlength>0);  /* the function cannot handle zero-length comparison */
  assert(first!=NULL);
  while (cur!=NULL && result<=0) {
    result=(int)*cur->first - (int)*first;
    if (result==0 && matchlength==cur->matchlength) {
      result=strncmp(cur->first,first,matchlength);
      if (result==0)
        return cur;
    } /* if */
    cur=cur->next;
  } /* while */
  return NULL;
}

/* ----- string list functions ----------------------------------- */
static stringlist *insert_string(stringlist *list,char *string)
{
  stringlist newlist;

  assert(list!=NULL);
  assert(string!=NULL);
  if (list->data==NULL) {
    /* inserted for the first time */
    newlist.length=0;
    newlist.size=2;
    newlist.data=calloc(newlist.size,sizeof(char*));
    newlist.strings=newlist.data;
    if (newlist.data==NULL)
      error(103);       /* insufficient memory (fatal error) */
    *list=newlist;
  } else if (list->length==list->size ||
             list->length==list->data+list->size-list->strings) {
    /* allocate more elements */
    newlist.length=list->length;
    newlist.size=list->size+list->size/2;
    newlist.data=realloc(list->data,newlist.size*sizeof(char*));
    newlist.strings=newlist.data+(list->strings-list->data);
    if (newlist.data==NULL)
      error(103);       /* insufficient memory (fatal error) */
    memset(newlist.data+list->size,0,list->size/2*sizeof(char*));
    *list=newlist;
  } /* if */
  if ((list->strings[list->length]=duplicatestring(string))==NULL)
    error(103);         /* insufficient memory (fatal error) */
  list->length++;
  return list;
}

static char *get_string(stringlist *list,int index)
{
  assert(list!=NULL);
  if (index>=0 && index<list->length)
    return list->strings[index];
  return NULL;
}

static int delete_string(stringlist *list,int index)
{
  assert(list!=NULL);
  assert(index==0);
  if (list->length>0) {
    free(list->strings[0]);
    list->strings[0]=NULL;
    list->strings++;
    list->length--;
    return TRUE;
  } /* if */
  return FALSE;
}

SC_FUNC void delete_stringtable(stringlist *list)
{
  int i;

  assert(list!=NULL);
  for (i=0; i<list->size; i++)
    free(list->data[i]);
  free(list->data);
  memset(list,0,sizeof(stringlist));
}


/* ----- alias table --------------------------------------------- */
static stringpair alias_tab = {NULL, NULL, NULL};   /* alias table */

SC_FUNC stringpair *insert_alias(char *name,char *alias)
{
  stringpair *cur;

  assert(name!=NULL);
  assert(strlen(name)<=sNAMEMAX);
  assert(alias!=NULL);
  assert(strlen(alias)<=sNAMEMAX);
  if ((cur=insert_stringpair(&alias_tab,name,alias,strlen(name)))==NULL)
    error(103);       /* insufficient memory (fatal error) */
  return cur;
}

SC_FUNC int lookup_alias(char *target,char *name)
{
  stringpair *cur=find_stringpair(alias_tab.next,name,strlen(name));
  if (cur!=NULL) {
    assert(strlen(cur->second)<=sNAMEMAX);
    strcpy(target,cur->second);
  } /* if */
  return cur!=NULL;
}

SC_FUNC void delete_aliastable(void)
{
  delete_stringpairtable(&alias_tab);
}

/* ----- include paths list -------------------------------------- */
static stringlist includepaths = {NULL, NULL, 0, 0};  /* directory list for include files */

SC_FUNC stringlist *insert_path(char *path)
{
  return insert_string(&includepaths,path);
}

SC_FUNC char *get_path(int index)
{
  return get_string(&includepaths,index);
}

SC_FUNC void delete_pathtable(void)
{
  delete_stringtable(&includepaths);
  assert(includepaths.strings==NULL);
}


/* ----- text substitution patterns ------------------------------ */
#if !defined NO_DEFINE

/* the substitution pairs by the prefix of their patterns */
#define SUBST_HASHSIZE  16384
static stringpair *substtab[SUBST_HASHSIZE];

/* the link to a pattern, or where to add it */
static stringpair **subst_link(char *name,int length)
{
  stringpair **link;
  unsigned int hash=0;
  int i;

  assert(name!=NULL);
  assert(length>0);
  assert(*name>='A' && *name<='Z' || *name>='a' && *name<='z' || *name=='_' || *name==PUBLIC_CHAR);
  for (i=0; i<length; i++)
    hash=hash*31+(unsigned char)name[i];
  link=&substtab[hash%SUBST_HASHSIZE];
  while (*link!=NULL && ((*link)->matchlength!=length || memcmp((*link)->first,name,length)!=0))
    link=&(*link)->next;
  return link;
}

SC_FUNC stringpair *insert_subst(char *pattern,char *substitution,int prefixlen)
{
  stringpair root;
  stringpair **link;

  assert(pattern!=NULL);
  assert(substitution!=NULL);
  link=subst_link(pattern,prefixlen);
  root.next=NULL;
  if (insert_stringpair(&root,pattern,substitution,prefixlen)==NULL)
    error(103);       /* insufficient memory (fatal error) */
  root.next->next=*link;
  *link=root.next;
  return *link;
}

SC_FUNC stringpair *find_subst(char *name,int length)
{
  return *subst_link(name,length);
}

SC_FUNC int delete_subst(char *name,int length)
{
  stringpair **link=subst_link(name,length);
  stringpair *item=*link;

  if (item==NULL)
    return FALSE;
  *link=item->next;
  free(item->first);
  free(item->second);
  free(item);
  return TRUE;
}

SC_FUNC void delete_substtable(void)
{
  stringpair root;
  int i;

  for (i=0; i<SUBST_HASHSIZE; i++) {
    if (substtab[i]!=NULL) {
      root.next=substtab[i];
      delete_stringpairtable(&root);
      substtab[i]=NULL;
    } /* if */
  } /* for */
}

#endif /* !defined NO_SUBST */


/* ----- input file list ----------------------------------------- */
static stringlist sourcefiles = {NULL, NULL, 0, 0};

SC_FUNC stringlist *insert_sourcefile(char *string)
{
  return insert_string(&sourcefiles,string);
}

SC_FUNC char *get_sourcefile(int index)
{
  return get_string(&sourcefiles,index);
}

SC_FUNC void delete_sourcefiletable(void)
{
  delete_stringtable(&sourcefiles);
  assert(sourcefiles.strings==NULL);
}


/* ----- source texts -------------------------------------------- */
#define SRCTEXT_HASHSIZE  1024
static srctext *srctexts[SRCTEXT_HASHSIZE];

static void read_srctext(srctext *src)
{
  unsigned char line[sLINEMAX+1];
  struct stat st;
  int size,len;
  void *fp;

  if ((fp=pc_opensrc(src->name))==NULL)
    return;
  size=sLINEMAX;
  if (stat(src->name,&st)==0) {
    if (S_ISDIR(st.st_mode)) {  /* ignore directories with the same name */
      pc_closesrc(fp);
      return;
    } /* if */
    size=(int)st.st_size;
  } /* if */
  size+=2;
  if ((src->text=(unsigned char *)malloc(size))==NULL)
    error(103);                 /* insufficient memory */

  while (pc_readsrc(fp,line,arraysize(line))!=NULL) {
    len=strlen((char *)line);
    if (src->length+len+2>size) {
      unsigned char *text;
      size=2*size+len+2;
      if ((text=(unsigned char *)realloc(src->text,size))==NULL)
        error(103);             /* insufficient memory */
      src->text=text;
    } /* if */
    memcpy(src->text+src->length,line,len);
    src->length+=len;
    /* a line ends at a zero byte */
    if ((len==0 || line[len-1]!='\n') && len<arraysize(line)-1 && !pc_eofsrc(fp))
      src->text[src->length++]='\0';
  } /* while */
  src->text[src->length]='\0';
  pc_closesrc(fp);
}

SC_FUNC srcfile *srcopen(char *filename)
{
  srctext *src;
  srcfile *file;
  unsigned int hash=0;
  char *ptr;

  for (ptr=filename; *ptr!='\0'; ptr++)
    hash=hash*31+(unsigned char)*ptr;
  hash%=SRCTEXT_HASHSIZE;
  for (src=srctexts[hash]; src!=NULL && strcmp(src->name,filename)!=0; src=src->next)
    /* nothing */;
  if (src==NULL) {
    if ((src=(srctext *)calloc(1,sizeof(srctext)))==NULL)
      error(103);               /* insufficient memory */
    src->next=srctexts[hash];
    srctexts[hash]=src;
    if ((src->name=duplicatestring(filename))==NULL)
      error(103);               /* insufficient memory */
    src->utf8=-1;
    read_srctext(src);
  } /* if */
  if (src->text==NULL)
    return NULL;

  if ((file=(srcfile *)malloc(sizeof(srcfile)))==NULL)
    error(103);                 /* insufficient memory */
  file->src=src;
  file->pos=0;
  file->eof=FALSE;
  return file;
}

SC_FUNC void srcclose(srcfile *file)
{
  assert(file!=NULL);
  free(file);
}

SC_FUNC void srcseek(srcfile *file,int pos)
{
  assert(file!=NULL);
  assert(pos>=0 && pos<=file->src->length);
  file->pos=pos;
  file->eof=FALSE;
}

SC_FUNC char *srcgets(srcfile *file,unsigned char *target,int maxchars)
{
  const unsigned char *text=file->src->text+file->pos;
  const unsigned char *end=file->src->text+file->src->length;
  unsigned char *ptr=target;

  if (text==end) {
    file->eof=TRUE;
    return NULL;
  } /* if */
  while (--maxchars>0) {
    if ((*ptr=*text)=='\0') {
      if (text==end)
        file->eof=TRUE;
      else
        text++;
      break;
    } /* if */
    text++;
    if (*ptr++=='\n')
      break;
  } /* while */
  *ptr='\0';
  file->pos=(int)(text-file->src->text);
  return (char *)target;
}

SC_FUNC void delete_srctexttable(void)
{
  int i;

  for (i=0; i<SRCTEXT_HASHSIZE; i++) {
    while (srctexts[i]!=NULL) {
      srctext *src=srctexts[i];
      srctexts[i]=src->next;
      free(src->name);
      free(src->text);
      free(src);
    } /* while */
  } /* for */
}


/* ----- skipped lines ------------------------------------------- */
#define SRCSKIP_HASHSIZE  4096
#define SRCSKIP_HASH(src,pos)   ((((size_t)(src)>>4)+(size_t)(pos))%SRCSKIP_HASHSIZE)
static srcskip *srcskips[SRCSKIP_HASHSIZE];

SC_FUNC srcskip *insert_srcskip(const srcskip *skip)
{
  srcskip **root=&srcskips[SRCSKIP_HASH(skip->src,skip->from)];
  srcskip *cur;

  if ((cur=(srcskip *)malloc(sizeof(srcskip)))==NULL)
    error(103);                 /* insufficient memory */
  *cur=*skip;
  cur->next=*root;
  *root=cur;
  return cur;
}

SC_FUNC srcskip *find_srcskip(const srcfile *file,int iflevel)
{
  srcskip *cur=srcskips[SRCSKIP_HASH(file->src,file->pos)];

  while (cur!=NULL && (cur->src!=file->src || cur->from!=file->pos
                       || cur->iflevel!=iflevel || cur->ctrlchar!=sc_ctrlchar))
    cur=cur->next;
  return cur;
}

SC_FUNC void delete_srcskiptable(void)
{
  int i;

  for (i=0; i<SRCSKIP_HASHSIZE; i++) {
    while (srcskips[i]!=NULL) {
      srcskip *cur=srcskips[i];
      srcskips[i]=cur->next;
      free(cur);
    } /* while */
  } /* for */
}


/* ----- documentation tags -------------------------------------- */
#if !defined SC_LIGHT
static stringlist docstrings = {NULL, NULL, 0, 0};

SC_FUNC stringlist *insert_docstring(char *string)
{
  return insert_string(&docstrings,string);
}

SC_FUNC char *get_docstring(int index)
{
  return get_string(&docstrings,index);
}

SC_FUNC void delete_docstring(int index)
{
  assert(index==0);
  delete_string(&docstrings, index);
}

SC_FUNC void delete_docstringtable(void)
{
  delete_stringtable(&docstrings);
  assert(docstrings.strings==NULL);
}
#endif /* !defined SC_LIGHT */


/* ----- autolisting --------------------------------------------- */
static stringlist autolist = {NULL, NULL, 0, 0};

SC_FUNC stringlist *insert_autolist(char *string)
{
  return insert_string(&autolist,string);
}

SC_FUNC char *get_autolist(int index)
{
  return get_string(&autolist,index);
}

SC_FUNC void delete_autolisttable(void)
{
  delete_stringtable(&autolist);
  assert(autolist.strings==NULL);
}


/* ----- value pair list ----------------------------------------- */
static valuepair heaplist = {NULL, 0, 0};
static valuepair *heaplist_last = &heaplist;

SC_FUNC valuepair *push_heaplist(long first, long second)
{
  valuepair *cur;
  if ((cur=malloc(sizeof(valuepair)))==NULL)
    error(103);       /* insufficient memory (fatal error) */

  cur->first=first;
  cur->second=second;
  cur->next=NULL;

  heaplist_last->next=cur;
  heaplist_last=cur;
  return cur;
}

SC_FUNC int popfront_heaplist(long *first, long *second)
{
  valuepair *front=heaplist.next;
  if (front==NULL)
    return 0;

  /* copy fields */
  *first=front->first;
  *second=front->second;

  /* unlink and free */
  heaplist.next=front->next;
  if (heaplist_last==front)
    heaplist_last=&heaplist;
  free(front);
  return 1;
}

SC_FUNC void delete_heaplisttable(void)
{
  valuepair *cur;
  while (heaplist.next!=NULL) {
    cur=heaplist.next;
    heaplist.next=cur->next;
    free(cur);
  } /* while */
  heaplist_last=&heaplist;
}


/* ----- debug information --------------------------------------- */
static stringlist dbgstrings = {NULL, NULL, 0, 0};

SC_FUNC stringlist *insert_dbgfile(const char *filename)
{
  if (sc_status==statWRITE && (sc_debug & sSYMBOLIC)!=0) {
    char string[_MAX_PATH+40];
    assert(filename!=NULL);
    assert(strlen(filename)+40<arraysize(string));
    sprintf(string,"F:%" PRIxC " %s",code_idx,filename);
    return insert_string(&dbgstrings,string);
  } /* if */
  return NULL;
}

SC_FUNC stringlist *insert_dbgline(int linenr)
{
  if (sc_status==statWRITE && (sc_debug & sSYMBOLIC)!=0) {
    char string[40];
    if (linenr>0)
      linenr--;         /* line numbers are zero-based in the debug information */
    strcpy(string,"L:");
    strcat(string,itoh((ucell)code_idx));
    strcat(string," ");
    strcat(string,itoh((ucell)linenr));
    return insert_string(&dbgstrings,string);
  } /* if */
  return NULL;
}

SC_FUNC stringlist *insert_dbgsymbol(symbol *sym)
{
  if (sc_status==statWRITE && (sc_debug & sSYMBOLIC)!=0) {
    char string[2*sNAMEMAX+128];
    char symname[2*sNAMEMAX+16];

    funcdisplayname(symname,sym->name);
    /* address tag:name codestart codeend ident vclass [tag:dim ...] */
    if (sym->ident==iFUNCTN) {
      sprintf(string,"S:%" PRIxC " %x:%s %" PRIxC " %" PRIxC " %x %x",
              sym->addr,sym->tag,symname,sym->addr,sym->codeaddr,sym->ident,sym->vclass);
    } else {
      sprintf(string,"S:%" PRIxC " %x:%s %" PRIxC " %" PRIxC " %x %x",
              sym->addr,sym->tag,symname,sym->codeaddr,code_idx,sym->ident,sym->vclass);
    } /* if */
    if (sym->ident==iARRAY || sym->ident==iREFARRAY) {
      #if !defined NDEBUG
        int count=sym->dim.array.level;
      #endif
      symbol *sub;
      strcat(string," [ ");
      for (sub=sym; sub!=NULL; sub=sub->child) {
        assert(sub->dim.array.level==count--);
        sprintf(string+strlen(string),"%x:%x ",sub->x.tags.index,sub->dim.array.length);
      } /* for */
      strcat(string,"]");
    } /* if */

    return insert_string(&dbgstrings,string);
  } /* if */
  return NULL;
}

SC_FUNC char *get_dbgstring(int index)
{
  return get_string(&dbgstrings,index);
}

SC_FUNC void delete_dbgstringtable(void)
{
  delete_stringtable(&dbgstrings);
  assert(dbgstrings.strings==NULL);
}
