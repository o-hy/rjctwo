
#include "stdio.h"
#include "stdlib.h"
#include "conio.h"
#include "windows.h"
#include "ctype.h"

struct userinfo  //定义结构体。
{
	char userName[10];
	char userpwd[10];
	struct userinfo * next;
}*userhead,*userp;


typedef struct stu  //嵌套结构体。
{
	float English;
	float Physics;
	float Math;
	float Ideology;
	float C_language;
}GRADE;

struct student  //定义结构体。
{
	char Number[10];
	char Name[10];
	GRADE Grade;
	struct student * next;
}*head,*p,*pr;


struct userinfo * openuserfile(){
	FILE * ufile;
	struct userinfo *userp;
	userp=(struct userinfo *)malloc(sizeof(struct userinfo));//开空间。
	userp->next=NULL;
	//file=fopen("E:\\DevSoft\\CDev\\ScoreMng\\studentscore.txt","a+");//打开文件,可读可写
	ufile=fopen("formuserinfo.txt","a+");//打开文件,可读可写
	if(ufile==NULL)
	{
	  printf("所指定的文件不能被打开，请与管理员联系.\n");
	  exit(1);//结束程序的执行
	}

	if(ufile!=NULL)
	{
		struct userinfo * qt;
		struct userinfo * qe;
		qe=(struct userinfo *)malloc(sizeof(struct userinfo));
		qe->next=NULL;
		qe=userp;
		while(!feof(ufile))//feof函数判断光标后是否还有内容，有，返回0；没有，返回非0，它只判断，不读取内容
		{
			qt=(struct userinfo *)malloc(sizeof(struct userinfo));
			qt->next=NULL;
			/*if(fread(qt,sizeof(struct student),1,file)!=NULL){//从文件中读出数据
				qe->next=qt;
				qe=qe->next;
			}*/
			fscanf(ufile,"%s\t\t%s",&qt->userName,&qt->userpwd);		
			qe->next=qt;
			qe=qe->next;
		}	
	}
	fclose(ufile);
	return userp;
}
int openfile(){
	FILE * file;
	head=(struct student *)malloc(sizeof(struct student));//开空间。
	head->next=NULL;
	//file=fopen("E:\\DevSoft\\CDev\\ScoreMng\\studentscore.txt","a+");//打开文件,可读可写
	file=fopen("formstuscore.txt","a+");//打开文件,可读可写
	if(file==NULL)
	{
	   printf("所指定的文件不能被打开，请与管理员联系.\n");
	   exit(1);//结束程序的执行
	}

	if(file!=NULL)
	{
		struct student * qt;
		struct student * qe;
		qe=(struct student *)malloc(sizeof(struct student));
		qe->next=NULL;
		qe=head;
		while(!feof(file))
		{
			qt=(struct student *)malloc(sizeof(struct student));
			qt->next=NULL;
			/*if(fread(qt,sizeof(struct student),1,file)!=NULL){//从文件中读出数据
				qe->next=qt;
				qe=qe->next;
			}*/
			fscanf(file,"%s\t\t%s\t\t%f\t\t%f\t\t%f\t\t%f\t\t%f\n",&qt->Number,&qt->Name,&qt->Grade.English,&qt->Grade.Physics,&qt->Grade.Math,&qt->Grade.Ideology,&qt->Grade.C_language);
			qe->next=qt;
			qe=qe->next;
		}	
	}
	fclose(file);
	return 1;
}

int New_Student_Grade()//输入新的学生信息和成绩。
{
	FILE * file;
	int i;
	i=1;
	struct student * newNode;
	struct student * currentNode;


	//file=fopen("E:\\DevSoft\\CDev\\ScoreMng\\studentscore.txt","a+");//打开文件,可读可写。
	file=fopen("formstuscore.txt","a+");
	if(file==NULL)
	{
		printf("所指定的文件不能被打开，请与管理员联系.\n");
	    exit(1);//结束程序的执行
	
	}

	if(file!=NULL)
	{
		struct student * qt;
		struct student * qe;	

		qe=(struct student *)malloc(sizeof(struct student));
		qe->next=NULL;

		qe=head;
		while(qe->next!=NULL)
		{
			qe=qe->next;
		}
		currentNode=qe;
	
		while(i)
		{
			newNode=(struct student *)malloc(sizeof(struct student));//开辟一个新的空间
			newNode->next=NULL;			
			system("cls");//清屏
			printf("\t\tplease input a student`s information:\n");
			printf("\n");
			printf("please input the student`s number:\n");
			scanf("%s",&newNode->Number);
			printf("please input the student`s Name:\n");
			scanf("%s",&newNode->Name);
			printf("please input the student`s English gread:\n");
			scanf("%f",&newNode->Grade.English);
			printf("please input the student`s Physics gread:\n");
			scanf("%f",&newNode->Grade.Physics);
			printf("please input the student`s Math gread:\n");
			scanf("%f",&newNode->Grade.Math);
			printf("please input the student`s Ideology gread:\n");
			scanf("%f",&newNode->Grade.Ideology);
			printf("please input the student`s C_language gread:\n");
			scanf("%f",&newNode->Grade.C_language);

			currentNode->next=newNode;//链接两个节点
			currentNode=newNode;

			//fwrite(newNode,sizeof(student),1,file);//写入文件。
			fprintf(file,"%10s\t\t%10s\t\t%8.2f\t\t%8.2f\t\t%8.2f\t\t%8.2f\t\t%8.2f\n",newNode->Number,newNode->Name,newNode->Grade.English,newNode->Grade.Physics,
			newNode->Grade.Math,newNode->Grade.Ideology,newNode->Grade.C_language);		
			qe=currentNode;
			printf("\t是否还要继续输入新的学生成绩？");
			printf("\n");
			printf("\n");
			printf("\t\t1-Yes\t\t0-No");
			printf("\n");
			printf("\n");
			printf("\t\t    ");
			scanf("%d",&i);
			if(i==0)
			{
				return 0;
			}
		}
	}
		
	fclose(file);
	return 0;
}//输入新的学生信息和成绩。

int getNextLinePos(FILE *p){//在文件中使指针定位到下一行
	int ch; 
	int curpos = 0;
	ch=getc(p);
	curpos = ftell(p);
	while(ch!=EOF){
		putchar(ch);
		ch=getc(p);
		if(ch == '\n')
		{
			break;
		}
	}
	return (ftell(p) - curpos + 1);
}

student * Amend_Student_Name(student * mpr,int mp) //修改学生名字。
{
	system("color 9e");
	system("cls");
	FILE *mfile;
	mfile=fopen("formstuscore.txt","r+");
	printf("please input the student`s name:\n");
	scanf("%s",&pr->next->Name);
	for(int i=0;i<mp;i++){
		fseek(mfile, getNextLinePos(mfile), SEEK_SET); 
	}
	fprintf(mfile,"%10s\t\t%10s\t\t%8.2f\t\t%8.2f\t\t%8.2f\t\t%8.2f\t\t%8.2f\n",pr->next->Number,pr->next->Name,pr->next->Grade.English,pr->next->Grade.Physics,
			pr->next->Grade.Math,pr->next->Grade.Ideology,pr->next->Grade.C_language);
	system("pause");
	return head;
}

student * Amend_Student_Number(struct student * mpr,int mp)  //修改学生学号。
{
	system("color 9e");
	system("cls");
	FILE *mfile;
	mfile=fopen("E:\\DevSoft\\CDev\\ScoreMng\\formstuscore.txt","r+");

	printf("please input the student`s number:\n");
	scanf("%s",&pr->next->Number);
	for(int i=0;i<mp;i++){
		fseek(mfile, getNextLinePos(mfile), SEEK_SET); 
	}
	fprintf(mfile,"%10s\t\t%10s\t\t%8.2f\t\t%8.2f\t\t%8.2f\t\t%8.2f\t\t%8.2f\n",pr->next->Number,pr->next->Name,pr->next->Grade.English,pr->next->Grade.Physics,
			pr->next->Grade.Math,pr->next->Grade.Ideology,pr->next->Grade.C_language);	
	system("pause");

	return head;
}

student * Amend_English_Grade(struct student * mpr,int mp) //修改英语成绩。
{
	FILE *mfile;
	system("color 9e");
	system("cls");
	mfile=fopen("E:\\DevSoft\\CDev\\ScoreMng\\formstuscore.txt","r+");
	for(int i=0;i<mp;i++){
		fseek(mfile, getNextLinePos(mfile), SEEK_SET); 
	}	

	printf("please input the student`s English gread:\n");
	scanf("%f",&pr->next->Grade.English);
	fprintf(mfile,"%10s\t\t%10s\t\t%8.2f\t\t%8.2f\t\t%8.2f\t\t%8.2f\t\t%8.2f\n",pr->next->Number,pr->next->Name,pr->next->Grade.English,pr->next->Grade.Physics,
			pr->next->Grade.Math,pr->next->Grade.Ideology,pr->next->Grade.C_language);	
	system("pause");
	return head;
}

student *Amend_Math_Grade(struct student * mpr,int mp)//修改数学成绩。
{
	FILE *mfile;
	system("color 9e");
	system("cls");
	mfile=fopen("E:\\DevSoft\\CDev\\ScoreMng\\formstuscore.txt","r+");
	for(int i=0;i<mp;i++){
		fseek(mfile, getNextLinePos(mfile), SEEK_SET); 
	}

	printf("please input the studewo s Math gread:\n");
	scanf("%f",&pr->next->Grade.Math);
	fprintf(mfile,"%10s\t\t%10s\t\t%8.2f\t\t%8.2f\t\t%8.2f\t\t%8.2f\t\t%8.2f\n",pr->next->Number,pr->next->Name,pr->next->Grade.English,pr->next->Grade.Physics,
			pr->next->Grade.Math,pr->next->Grade.Ideology,pr->next->Grade.C_language);	
	system("pause");
	return head;
}

student * Amend_C_Language_Grade(struct student * mpr,int mp)//修改c语言成绩。
{
	FILE *mfile;
	system("color 9e");
	system("cls");
	mfile=fopen("E:\\DevSoft\\CDev\\ScoreMng\\formstuscore.txt","r+");
	for(int i=0;i<mp;i++){
		fseek(mfile, getNextLinePos(mfile), SEEK_SET); 
	}
	printf("please input the student`s C_language gread:\n");
	scanf("%f",&pr->next->Grade.C_language);

	fprintf(mfile,"%10s\t\t%10s\t\t%8.2f\t\t%8.2f\t\t%8.2f\t\t%8.2f\t\t%8.2f\n",pr->next->Number,pr->next->Name,pr->next->Grade.English,pr->next->Grade.Physics,
			pr->next->Grade.Math,pr->next->Grade.Ideology,pr->next->Grade.C_language);	
	system("pause");
	return head;
}

student* Amend_Physics_Grade(struct student * mpr,int mp)//修改物理成绩。
{
	FILE *mfile;
	system("color 9e");
	system("cls");
	mfile=fopen("E:\\DevSoft\\CDev\\ScoreMng\\formstuscore.txt","r+");
	for(int i=0;i<mp;i++){
		fseek(mfile, getNextLinePos(mfile), SEEK_SET); 
	}

	printf("please input the student`s Physics gread:\n");
	scanf("%f",&pr->next->Grade.Physics);
	fprintf(mfile,"%10s\t\t%10s\t\t%8.2f\t\t%8.2f\t\t%8.2f\t\t%8.2f\t\t%8.2f\n",pr->next->Number,pr->next->Name,pr->next->Grade.English,pr->next->Grade.Physics,
			pr->next->Grade.Math,pr->next->Grade.Ideology,pr->next->Grade.C_language);	
	system("pause");
	return head;
}

student * Amend_Ideology_Grade(struct student * mpr,int mp)//修改德育成绩。
{
	FILE *mfile;
	system("color 9e");
	system("cls");
	mfile=fopen("E:\\DevSoft\\CDev\\ScoreMng\\formstuscore.txt","r+");
	for(int i=0;i<mp;i++){
		fseek(mfile, getNextLinePos(mfile), SEEK_SET); 
	}

	printf("please input the student`s Ideology gread:\n");
	scanf("%f",&pr->next->Grade.Ideology);

	fprintf(mfile,"%10s\t\t%10s\t\t%8.2f\t\t%8.2f\t\t%8.2f\t\t%8.2f\t\t%8.2f\n",pr->next->Number,pr->next->Name,pr->next->Grade.English,pr->next->Grade.Physics,
			pr->next->Grade.Math,pr->next->Grade.Ideology,pr->next->Grade.C_language);		
	system("pause");

	return 0;
}

student * Amend_Student_Score(struct student * mpr,int mp)//修改学生成绩界面。
{
	int i=1;
	char ch;
	while(i)
	{
		system("color 3e");
		system("cls");

	    printf("\t\t☆☆☆☆★★★☆☆☆☆☆☆☆☆☆★★★☆☆☆☆☆☆\n");
		printf("\n");
		printf("\t\t※※※					    ※※※\n");
		printf("				1 - 修改英语成绩。\n");
		printf("\n");
		printf("\t\t※※※					    ※※※\n");
		printf("				2 - 修改数学成绩。\n");
		printf("\n"); 
		printf("\t\t※※※					    ※※※\n");
		printf("				3 - 修改C语言成绩。\n");
		printf("\n");
		printf("\t\t※※※					    ※※※\n");
		printf("				4 - 修改物理成绩。\n");
		printf("\n");
		printf("\t\t※※※					    ※※※\n");
		printf("				5 - 修改德育成绩。\n");
		printf("\n");
		printf("\t\t※※※				  	    ※※※\n");
		printf("				0 - 返回上级菜单。\n");
		printf("\n");
		printf("\t\t※※※					    ※※※\n");
		printf("\n");
		printf("\t\t☆☆☆☆★★★☆☆☆☆☆☆☆☆☆★★★☆☆☆☆☆☆\n");
		printf("\n");
		printf("\n");
		printf("\t\t请选择修改的内容：\n");
		printf("\t\t\t");
		ch=getchar();
		switch(ch)
		{
			case '1':
				Amend_English_Grade(head,mp);
				break;
			case '2':
				Amend_Math_Grade(head,mp);
				break;
			case '3':
				Amend_C_Language_Grade(head,mp);
				break;
			case '4':
				Amend_Physics_Grade(head,mp);
				break;
			case '5':
				Amend_Ideology_Grade(head,mp);
				break;
			case '0':
				return 0;
				break;
		}
	}
	return head;
}

student * Again_Input(student *)//重新输入学生信息和成绩。
{
	system("color 9e");
	system("cls");

	printf("please input the student`s number:\n");
	scanf("%s",&pr->next->Number);
	printf("please input the student`s Name:\n");
	scanf("%s",&pr->next->Name);
	printf("please input the student`s English gread:\n");
	scanf("%f",&pr->next->Grade.English);
	printf("please input the student`s Physics gread:\n");
	scanf("%f",&pr->next->Grade.Physics);
	printf("please input the student`s Math gread:\n");
	scanf("%f",&pr->next->Grade.Math);
	printf("please input the student`s Ideology gread:\n");
	scanf("%f",&pr->next->Grade.Ideology);
	printf("please input the student`s C_language gread:\n");
	scanf("%f",&pr->next->Grade.C_language);
	printf("已重新录入完成！\n");

	Sleep(1200);
	
	return head;
}




int Amend_Student_Grade()//修改学生信息和成绩。
{
	char ch;
	char str1[10];
	int a=0;
	int mp=0;
	system("color 1e");
	system("cls");
	printf("\t\t是否要修改学生信息和成绩？\n");
	printf("\n");
	printf("\n");
	printf("\t\t1-Yes			0-No\n");
	printf("\t\t\t\t");
	scanf("%d",&a);
	if(a==0)
	{
		return 0;
	}
	system("cls");
	printf("\t\t请输入需要修改学生的名字 :\n");
	printf("\t\t\t\t");
	scanf("%s",&str1);
	pr=head;

	while(pr->next!=NULL&&strcmp(pr->next->Name,str1))
	{
		pr=pr->next;
		mp++;
	}
	if(pr==NULL)
	{
		system("cls");
		printf("没有该学生的成绩记录！\n");
		Sleep(1500);
		return 0;
	}
	while(1)
	{
		system("color 3e");
		system("cls");
		
		printf("\t\t☆☆☆☆★★★☆☆☆☆☆☆☆☆☆★★★☆☆☆☆☆☆\n");
		printf("\n");
		printf("\t\t※※※					   ※※※\n");
		printf("				1 - 修改学生学号。\n");
		printf("\n");
		printf("\t\t※※※					   ※※※\n");
		printf("				2 - 修改学生姓名。\n");
		printf("\n"); 
		printf("\t\t※※※					   ※※※\n");
		printf("				3 - 修改学生成绩。\n");
		printf("\n");
		printf("\t\t※※※					   ※※※\n");
		printf("				4 - 重新录入学生信息和成绩。\n");
		printf("\n"); 
		printf("\t\t※※※					   ※※※\n");
		printf("				0 - 返回主界面。\n");
		printf("\n");
		printf("\t\t☆☆☆☆★★★☆☆☆☆☆☆☆☆☆★★★☆☆☆☆☆☆\n");
		printf("\n");
		printf("\n");
		printf("\t\t请选择修改的内容：\n");
		printf("\t\t\t\t  ");
		ch=getchar();
		switch(ch)
		{
			case '1':
				Amend_Student_Number(head,mp);
				break;
			case '2':
				Amend_Student_Name(head,mp);
				break;
			case '3':
				Amend_Student_Score(head,mp);
				break;
			case '4':
				Again_Input(head);
				break;
			case '0':
				return 0;
				break;
		}
	}
	return 0;
} 

int Remove_student_Grade()//删除学生成绩和信息。
{
	char str3[10];
	int t;
	p=head;
	system("cls");
	printf("\n");
	printf("\n");
	printf("\t\t请输入要删除同学的名字：\n");
	printf("\n");
	printf("\n");
	printf("\t\t\t");

	scanf("%s",&str3);
	printf("\n");
	printf("\n");
	printf("\n");
	printf("\t\t是否要删除该学生的成绩？\n");
	printf("\t\t1-Yes		0-No\n");
	printf("\n");
	printf("\n");
	printf("\t\t\t\t");
	scanf("%d",&t);
	if(t==0)
	{
		return 0;
	}
	else
		if(head->Name==str3)
		{
			p=head;
			head=head->next;
		}
		else
		{
			pr=head;
			while(pr->next!=NULL&&strcmp(pr->next->Name,str3))
			{
				pr=pr->next;
			}

			if(pr==NULL)
			{
				printf("\n");
				printf("\n");
				printf("\n");
				printf("\t\t没有该学生的成绩记录！\n");
			}	
			else
			{
				p=pr->next;
				pr->next=p->next;
				FILE * file;
				//file=fopen("E:\\DevSoft\\CDev\\ScoreMng\\studentscore.txt","w+");//打开文件,可读可写。
				file=fopen("E:\\DevSoft\\CDev\\ScoreMng\\formstuscore.txt","w+");
				pr=head;
				while(pr->next!=NULL)
				{
					pr=pr->next;
					//fwrite(pr,sizeof(student),1,file);//写入文件。
					fprintf(file,"%s\t\t%s\t\t%.2f\t\t%.2f\t\t%.2f\t\t%.2f\t\t%.2f\n",pr->Number,pr->Name,pr->Grade.English,pr->Grade.Physics,
			pr->Grade.Math,pr->Grade.Ideology,pr->Grade.C_language);
				}				
				fclose(file);

				system("cls");
				printf("\n");
				printf("\n");
				printf("\n");
				printf("\t该同学的成绩已经删除，三秒钟后自动返回到上一级菜单。\n");				
				Sleep(3000);
			}
		}
	return 0;
}



int Output_Student_Grade()//输出学生信息和成绩。
{	

	int i;
	system("color 1e");
	system("cls");

	printf("   学号		姓名	    英语	物理	   C语言	数学	  德育\n");
	printf("\n");
	pr=head->next;
	while(pr!=NULL)
	{
		printf("%10s%10s%12.2f%12.2f%12.2f%12.2f%12.2f\n",pr->Number,pr->Name,pr->Grade.English,pr->Grade.Physics,
			pr->Grade.C_language,pr->Grade.Math,pr->Grade.Ideology);
		pr=pr->next;
	}

	printf("\n");
	printf("\n\n\n");
	printf("\t\t\t	是否还进行其他操作？\n");
	printf("\n");
	printf("\n");
	printf("\t\t \t      1-Yes		0-No\n");
	printf("\n");
	printf("\n");
	printf("\t\t\t\t\t");
	scanf("%d",&i);

	if(i==0)
	{
		exit(0);
	}
	return 0;
}

int Sreach_Student_Grade()
{
	char str4[10];
	//char ch;

	system("cls");

	printf("\n");
	printf("\n");
	printf("\n");
	printf("\t\t请输入您要查找的学生的名字：\n");\
	scanf("%s",&str4);
	system("cls");
	printf("   学号		姓名	    英语	物理	   C语言	数学	  德育\n");
	printf("\n");

	p=head;
	while(p->next!=NULL&&strcmp(p->next->Name,str4))
	{
		p=p->next;
	}
	if(p->next==NULL)
	{
		system("cls");
		printf("\n");
		printf("\n");
		printf("\n");
		printf("\t\t没有该学生的成绩记录！\n");
		return 0;
	}

	printf("%10s%10s%10.2f%12.2f%12.2f%12.2f%12.2f\n",p->next->Number,p->next->Name,p->next->Grade.English,p->next->Grade.Physics,
			p->next->Grade.C_language,p->next->Grade.Math,p->next->Grade.Ideology);
	
	printf("\n");
	printf("\n");
	printf("\n");
	printf("\t\t\t");
	system("pause");
	return 0;
}

int Good_English()
{
	struct student *q=head->next;
	system("cls");
	printf("   学号		姓名	    英语\n");
	printf("\n");

	while(q!=NULL)
	{
		if(q->Grade.English>85)
		{
			printf("%10s%10s%10.2f\n",q->Number,q->Name,q->Grade.English);
		}
		q=q->next;
	}

	printf("\n");
	printf("\n");
	printf("\n");
	printf("\t\t");
	system("pause");
	return 0;
}

int Good_C_language()
{
	struct student *w=head->next;
	system("cls");
	printf("   学号		姓名	   C语言\n");
	printf("\n");

	while(w!=NULL)
	{
		if(w->Grade.C_language>85)
		{
			printf("%10s%10s%10.2f\n",w->Number,w->Name,w->Grade.C_language);
		}
		w=w->next;
	}

	printf("\n");
	printf("\n");
	printf("\n");
	printf("\t\t");
	system("pause");
	return 0;
}

int Good_Ideology()
{
	struct student *e=head->next;
	system("cls");
	printf("   学号		姓名	    德育\n");
	printf("\n");

	while(e!=NULL)
	{
		if(e->Grade.Ideology>85)
		{
			printf("%10s%10s%10.2f\n",e->Number,e->Name,e->Grade.Ideology);
		}
		e=e->next;
	}

	printf("\n");
	printf("\n");
	printf("\n");
	printf("\t\t");
	system("pause");
	return 0;
}

int Good_Math()
{
	struct student *r=head->next;
	system("cls");
	printf("   学号		姓名	    数学\n");
	printf("\n");

	while(r!=NULL)
	{
		if(r->Grade.Math>85)
		{
			printf("%10s%10s%10.2f\n",r->Number,r->Name,r->Grade.Math);
		}
		r=r->next;
	}

	printf("\n");
	printf("\n");
	printf("\n");
	printf("\t\t");
	system("pause");
	return 0;
}

int Good_Physics()
{
	struct student *t=head->next;
	system("cls");
	printf("   学号		姓名	   物理\n");
	printf("\n");

	while(t!=NULL)
	{
		if(t->Grade.Physics>85)
		{
			printf("%10s%10s%10.2f\n",t->Number,t->Name,t->Grade.Physics);
		}
		t=t->next;
	}

	printf("\n");
	printf("\n");
	printf("\n");
	printf("\t\t");
	system("pause");
	return 0;
}

int Good()
{
	char ch;
	while(1)
	{
		system("color 3e");
		system("cls");
		
		printf("\t\t☆☆☆☆★★★☆☆☆☆☆☆☆☆☆★★★☆☆☆☆☆☆\n");
		printf("\n");
		printf("\t\t※※※					   ※※※\n");
		printf("				1 - 英语。\n");
		printf("\n");
		printf("\t\t※※※					   ※※※\n");
		printf("				2 - C语言。\n");
		printf("\n"); 
		printf("\t\t※※※					   ※※※\n");
		printf("				3 - 数学。\n");
		printf("\n");
		printf("\t\t※※※					   ※※※\n");
		printf("				4 - 德育。\n");
		printf("\n"); 
		printf("\t\t※※※					   ※※※\n");
		printf("				5 - 物理。\n");
		printf("\n"); 
		printf("\t\t※※※					   ※※※\n");
		printf("				0 - 返回主界面。\n");
		printf("\n");
		printf("\t\t☆☆☆☆★★★☆☆☆☆☆☆☆☆☆★★★☆☆☆☆☆☆\n");
		printf("\n");
		printf("\n");
		printf("\t\t请选择查看科目：\n");
		printf("\t\t\t\t  ");
		ch=getchar();

		switch(ch)
		{
			case '1':
				Good_English();
				break;
			case '2':
				Good_C_language();
				break;
			case '3':
				Good_Math();
				break;
			case '4':
				Good_Ideology();
				break;
			case '5':
				Good_Physics();
				break;
			case '0':
				return 0;
				break;
		}
	}
	return 0;
}

int Flunk_English()
{
	struct student *Q1=head->next;

	system("cls");

	printf("   学号		姓名	    英语\n");
	printf("\n");

	while(Q1!=NULL)
	{
		if(Q1->Grade.English<60)
		{
			printf("%10s%10s%10.2f\n",Q1->Number,Q1->Name,Q1->Grade.English);	
		}
		Q1=Q1->next;
	}
	printf("\n");
	printf("\n");
	printf("\n");
	printf("\t\t");
	system("pause");
	return 0;
}

int Flunk_C_language()
{
	struct student *Q2=head->next;

	system("cls");

	printf("   学号		姓名	    C语言\n");
	printf("\n");

	while(Q2!=NULL)
	{
		if(Q2->Grade.C_language<60)
		{
			printf("%10s%10s%10.2f\n",Q2->Number,Q2->Name,Q2->Grade.C_language);
		}
		Q2=Q2->next;
	}

	printf("\n");
	printf("\n");
	printf("\n");
	printf("\t\t");
	system("pause");
	return 0;
}

int Flunk_Ideology()
{
	struct student *Q3=head->next;

	system("cls");

	printf("   学号		姓名	   德育 \n");
	printf("\n");
	while(Q3!=NULL)
	{
		if(Q3->Grade.Ideology<60)
		{
			printf("%10s%10s%10.2f\n",Q3->Number,Q3->Name,Q3->Grade.Ideology);	
		}
		Q3=Q3->next;
	}

	printf("\n");
	printf("\n");
	printf("\n");
	printf("\t\t");
	system("pause");
	return 0;
}

int Flunk_Math()
{
	struct student *Q4=head->next;

	system("cls");

	printf("   学号		姓名	    数学\n");
	printf("\n");

	while(Q4!=NULL)
	{
		if(Q4->Grade.Math<60)
		{
			printf("%10s%10s%10.2f\n",Q4->Number,Q4->Name,Q4->Grade.Math);
		}
		Q4=Q4->next;
	}

	printf("\n");
	printf("\n");
	printf("\n");
	printf("\t\t");
	system("pause");
	return 0;
}

int Flunk_Physics()
{
	struct student *Q5=head->next;

	system("cls");

	printf("   学号		姓名	    物理\n");
	printf("\n");
	while(Q5!=NULL)
	{
		if(Q5->Grade.Physics<60)
		{
			printf("%10s%10s%10.2f\n",Q5->Number,Q5->Name,Q5->Grade.Physics);
		}
		Q5=Q5->next;
	}

	printf("\n");
	printf("\n");
	printf("\n");
	printf("\t\t");
	system("pause");
	return 0;
}

int Flunk()
{
	char ch;
	while(1)
	{
		system("color 3e");
		system("cls");
		
		printf("\t\t☆☆☆☆★★★☆☆☆☆☆☆☆☆☆★★★☆☆☆☆☆☆\n");
		printf("\n");
		printf("\t\t※※※					   ※※※\n");
		printf("				1 - 英语。\n");
		printf("\n");
		printf("\t\t※※※					   ※※※\n");
		printf("				2 - C语言。\n");
		printf("\n"); 
		printf("\t\t※※※					   ※※※\n");
		printf("				3 - 数学。\n");
		printf("\n");
		printf("\t\t※※※					   ※※※\n");
		printf("				4 - 德育。\n");
		printf("\n"); 
		printf("\t\t※※※					   ※※※\n");
		printf("				5 - 物理。\n");
		printf("\n"); 
		printf("\t\t※※※					   ※※※\n");
		printf("				0 - 返回上级界面。\n");
		printf("\n");
		printf("\t\t☆☆☆☆★★★☆☆☆☆☆☆☆☆☆★★★☆☆☆☆☆☆\n");
		printf("\n");
		printf("\n");
		printf("\t\t请选择查看科目：\n");
		printf("\t\t\t\t  ");
		ch=getchar();

		switch(ch)
		{
			case '1':
				Flunk_English();
				break;
			case '2':
				Flunk_C_language();
				break;
			case '3':
				Flunk_Math();
				break;
			case '4':
				Flunk_Ideology();
				break;
			case '5':
				Flunk_Physics();
				break;
			case '0':
				return 0;
				break;
		}
	}
	return 0;
}

int Total()
{
	struct student *pt=head->next;

	float sum1;
	float sum2;

	system("cls");

	printf("   学号		姓名	    总分	平均分\n");
	printf("\n");
	while(pt!=NULL)
	{
		sum1=pt->Grade.C_language+pt->Grade.English+pt->Grade.Ideology+pt->Grade.Math+pt->Grade.Physics;
		sum2=sum1/5;
		printf("%10s%10s%14.2f%15.2f\n",pt->Number,pt->Name,sum1,sum2);
		pt=pt->next;
	}

	printf("\n");
	printf("\n");
	printf("\n");
	printf("\t\t");
	system("pause");
	return 0;
}

int sort_English(){//按英语成绩升序排序
	struct student * first,*s,*q,*t;
	s = head->next;   
	if(s!=NULL){//插入排序法	
		first=s->next;
		s->next=NULL;	
		while(first!=NULL){	
			t=first;
			p=head;
			q=head->next;			
			while((q!=NULL) && (t->Grade.English >= q->Grade.English)){					
				p=q;
				q=q->next;
			}			
			first=first->next;
			p->next=t;
			t->next=q;		
		}
	}
   return 0;
}

int sort_C_language(){//按C语言成绩排序
return 0;
}

int sort_Math(){// 按数学成绩排序
return 0;
}

int sort_Ideology(){//按德育成绩排序
return 0;
}

int sort_Physics(){//按物理成绩排序
return 0;
}

int sortScore(){//成绩排序主界面
		char ch;
	while(1)
	{
		system("color 3e");
		system("cls");
		
		printf("\t\t☆☆☆☆★★★☆☆☆☆☆☆☆☆☆★★★☆☆☆☆☆☆\n");
		printf("\n");
		printf("\t\t※※※					   ※※※\n");
		printf("				1 - 按英语成绩排序。\n");
		printf("\n");
		printf("\t\t※※※					   ※※※\n");
		printf("				2 - 按C语言成绩排序。\n");
		printf("\n"); 
		printf("\t\t※※※					   ※※※\n");
		printf("				3 - 按数学成绩排序。\n");
		printf("\n");
		printf("\t\t※※※					   ※※※\n");
		printf("				4 - 按德育成绩排序。\n");
		printf("\n"); 
		printf("\t\t※※※					   ※※※\n");
		printf("				5 - 按物理成绩排序。\n");
		printf("\n"); 
		printf("\t\t※※※					   ※※※\n");
		printf("				0 - 返回上级界面。\n");
		printf("\n");
		printf("\t\t☆☆☆☆★★★☆☆☆☆☆☆☆☆☆★★★☆☆☆☆☆☆\n");
		printf("\n");
		printf("\n");
		printf("\t\t请选择查看科目：\n");
		printf("\t\t\t\t  ");
		ch=getchar();

		switch(ch)
		{
			case '1':
				sort_English();
				break;
			case '2':
				sort_C_language();
				break;
			case '3':
				sort_Math();
				break;
			case '4':
				sort_Ideology();
				break;
			case '5':
				sort_Physics();
				break;
			case '0':
				return 0;
				break;
		}
	}
	return 0;
}

int Statistics_Student_Grade()//学生成绩统计。
{
	char ch;
	while(1)
	{
		system("color 3e");
		system("cls");
		
		printf("\t\t☆☆☆☆★★★☆☆☆☆☆☆☆☆☆★★★☆☆☆☆☆☆\n");
		printf("\n");
		printf("\t\t※※※					   ※※※\n");
		printf("				1 - 显示所有学生成绩。\n");
		printf("\n");
		printf("\t\t※※※					   ※※※\n");
		printf("				2 - 查看优秀学生成绩。\n");
		printf("\n"); 
		printf("\t\t※※※					   ※※※\n");
		printf("				3 - 查看不及格学生成绩。\n");
		printf("\n");
		printf("\t\t※※※					   ※※※\n");
		printf("				4 - 查看学生总分、平均分。\n");
		printf("\n");
		printf("\t\t※※※					   ※※※\n");
		printf("				5 - 按成绩排序。\n");
		printf("\n"); 
		printf("\t\t※※※					   ※※※\n");
		printf("				0 - 返回主界面。\n");
		printf("\n");
		printf("\t\t☆☆☆☆★★★☆☆☆☆☆☆☆☆☆★★★☆☆☆☆☆☆\n");
		printf("\n");
		printf("\n");
		printf("\t\t请选操作：\n");
		printf("\t\t\t\t  ");
		ch=getchar();
		switch(ch)
		{
			case '1':
				Output_Student_Grade();
				break;
			case '2':
				Good();
				break;
			case '3':
				Flunk();
				break;
			case '4':
				Total();
				break;
			case '5':
				sortScore();
				break;
			case '0':
				return 0;
				break;
		}
	}
	return 0;
}

int Exit_System()//退出系统并释放链表内存。
{
	int i;

	system("cls");

	printf("\n");
	printf("\n");
	printf("\n\n\n\n\n");

	printf("\t\t\t☆★☆★ 确定要退出系统吗？★☆★☆\n");
	printf("\n");
	printf("\n");
	printf("\t\t \t   1-Yes		 0-No\n");
	printf("\n");

	printf("\n");
	printf("\t\t\t\t\t");
	scanf("%d",&i);

	if(i==0)
	{
		return 0;
	}

	printf("\n");
	printf("\n");
	printf("\t\t\t	欢迎您再次使用系统！\n");
	printf("\n");
	printf("\t\t\t	系统正在自动退出。\n");

	Sleep(3000);

	if(head==NULL)
	{
		exit(0);
	}

	struct student * currentNode=head;
	struct student * nextNode=currentNode->next;

	while(currentNode!=NULL)
	{
		free(currentNode);
		currentNode = nextNode;
		if (currentNode!=NULL)  break;	
		nextNode = currentNode->next;
	}
	exit(0);
	return 0;
}

char encryption(char mw){	
	char mm;
	int m=(int)mw-8;
	if(m<33){
		m=m+94;
	}
	mm=(char)m;			
	return mm;
}

char decryption(char mw){
	char mingwen;
	int m;
	m=(int)mw+8;
	if(m>126){
		m=m-94;
	}
	mingwen=(char)m;
	return mingwen;
}


boolean login(){//用户登录
	 boolean uflag=false;
	 char uname[10];
	 char tch,upassword[10];
 	 struct userinfo * ue;
	 char *mw;
	 printf("\n");
	 printf("\n");
	 printf("\n");
	 printf("\t\t");
	 printf("请输入您的用户名:");
	 printf("\t");
	 scanf("%s",uname);
	 printf("\n");
	 printf("\t\t");
	 printf("请输入您的登陆密码:");
	 int k=0;
	 while(k<10 &&((tch=getch())!='\r')){
		if(tch==8 &&k>0){ //实现backspace键的功能，其中backspace键的ascii码是8  
              putchar('\b');  
              putchar(' ');  
              putchar('\b');  
              k--;  
         }  
		 if(!isdigit(tch)&&!isalpha(tch))//判断是否是数字或字符  
                continue;  
		 putchar('*');//在屏幕上以星号代替字符个数*/
         upassword[k++]=tch;//保存密码 		
	 }
	 upassword[k]=0;//结束字符串
	struct userinfo * uhead=openuserfile();//打开用户信息文件。
	ue=uhead->next;
	while(ue!=NULL){
		char temppsw[10];	
		int len =strlen(ue->userpwd);
		int i;		
			for(i=0;i<len;i++){
				temppsw[i]=decryption(ue->userpwd[i]);
				
			}
			temppsw[i]=0;
			
		if(strcmp(ue->userName,uname)==0 && strcmp(temppsw,upassword)==0){
			uflag=true;
			break;
		}
		ue=ue->next;
	}

	 while(!uflag)
	 {
		system("color 4e");
		system("cls");
		printf("\t\t\t");
		printf("你的用户名与密码输入有误，请重新输入！\n");
		printf("请输入您的用户名:");
		printf("\t");
		scanf("%s",uname);
		printf("\n");
		printf("\t\t");
		printf("请输入您的登陆密码:");
		k=0;
		while(k<10 &&((tch=getch())!='\r')){
			if(tch==8 && k>0){ //实现backspace键的功能，其中backspace键的ascii码是8  
				  putchar('\b');  
				  putchar(' ');  
				  putchar('\b');  
				  k--;  
			 }  
			 if(!isdigit(tch)&&!isalpha(tch))//判断是否是数字或字符  
					continue;  
			 putchar('*');//在屏幕上以星号代替字符个数*/
			 upassword[k++]=tch;//保存密码 		
		}
		upassword[k]=0;//结束字符串
		ue=uhead->next;
		while(ue!=NULL){
			char temppsw[10];
			int len =strlen(ue->userpwd);
			int i; 
			for(i=0;i<len;i++){
				temppsw[i]=decryption(ue->userpwd[i]);

			}
			temppsw[i]=0;//结束字符串
			if(strcmp(ue->userName,uname)==0 && strcmp(temppsw,upassword)==0){
				uflag=true;
				break;
			}
			ue=ue->next;
		}		
	 }
	return uflag;
}

boolean regist(){//用户注册
	FILE * ufile;
	boolean rflag=false;
	char runame[10];
	char rupswd[10];
	char tch,rerupswd[10];

	printf("\n");
	 printf("\n");
	 printf("\n");
	 printf("\t\t");
	 printf("请输入您要注册的用户名:");
	 printf("\t");
	 scanf("%s",runame);
	 printf("\n");
	 printf("\t\t");
	 printf("请输入您的注册密码:");
	 int k=0;
	 while(k<10 &&((tch=getch())!='\r')){
		if(tch==8 &&k>0){ //实现backspace键的功能，其中backspace键的ascii码是8  
              putchar('\b');  
              putchar(' ');  
              putchar('\b');  
              k--;  
         }  
		 if(!isdigit(tch)&&!isalpha(tch))//判断是否是数字或字符  
                continue;  
		 putchar('*');//在屏幕上以星号代替字符个数*/
         rupswd[k++]=tch;//保存密码 		
	 }
	 rupswd[k]=0;//结束字符串

	 printf("\n");
	 printf("\t\t");
	 printf("请再次输入您的注册密码:");	
	 k=0;
	 while(k<10 &&((tch=getch())!='\r')){
		if(tch==8 &&k>0){ //实现backspace键的功能，其中backspace键的ascii码是8  
              putchar('\b');  
              putchar(' ');  
              putchar('\b');  
              k--;  
         }  
		 if(!isdigit(tch)&&!isalpha(tch))//判断是否是数字或字符  
                continue;  
		 putchar('*');//在屏幕上以星号代替字符个数*/
         rerupswd[k++]=tch;//保存密码  
		
	 }
	 rerupswd[k]=0;//结束字符串
	 
	 while(strcmp(rerupswd,rupswd)){
		 int k=0;
		  system("cls");
		  printf("您两次输入的密码不一致，请重新输入您的注册密码:");
		  printf("\n");
		  printf("\t\t");
		  printf("请输入您的注册密码:");
		  while(k<10 &&((tch=getch())!='\r')){
			if(tch==8 &&k>0){ //实现backspace键的功能，其中backspace键的ascii码是8  
				  putchar('\b');  
				  putchar(' ');  
				  putchar('\b');  
				  k--;  
			 }  
			 if(!isdigit(tch)&&!isalpha(tch))//判断是否是数字或字符  
					continue;  
			 putchar('*');//在屏幕上以星号代替字符个数*/
			 rupswd[k++]=tch;//保存密码 		
		 }
		 rupswd[k]=0;//结束字符串

		 printf("\n");
		 printf("\t\t");
		 printf("请再次输入您的注册密码:");	
		 k=0;
		 while(k<10 &&((tch=getch())!='\r')){
			if(tch==8 &&k>0){ //实现backspace键的功能，其中backspace键的ascii码是8  
				  putchar('\b');  
				  putchar(' ');  
				  putchar('\b');  
				  k--;  
			 }  
			 if(!isdigit(tch)&&!isalpha(tch))//判断是否是数字或字符  
					continue;  
			 putchar('*');//在屏幕上以星号代替字符个数*/
			 rerupswd[k++]=tch;//保存密码  
			
		 }
		 rerupswd[k]=0;//结束字符串
	 }
	 struct userinfo * reguser;
	 reguser=(struct userinfo *)malloc(sizeof(struct userinfo));
	 reguser->next=NULL;
	 strcpy( reguser->userName,runame); 
	 //reguser->userName=runame;
	 int len=strlen(rupswd);
	 for(int i=0;i<len;i++){
		 rupswd[i]=encryption(rupswd[i]);
	 }
     
	 strcpy( reguser->userpwd,rupswd); 
	 //reguser->userpwd=rupswd;
	 struct userinfo * uhead=openuserfile();//打开用户信息文件。
	 ufile=fopen("formuserinfo.txt","a+");//打开文件,可读可写
	 if(ufile==NULL)
	 {
	     printf("所指定的文件不能被打开，注册失败.\n");
	     exit(1);//结束程序的执行
	 }else{
		 fprintf(ufile,"%s\t\t%s\n",reguser->userName,reguser->userpwd);
		 rflag=true;
	 }
	 fclose(ufile);
	 return rflag;
}


void showMainMenu(){
	 char ch;
	 system("color 6e");
	 system("cls");
	 openfile();
	 printf("\t\t☆☆☆☆★★★☆☆☆☆☆☆☆☆☆★★★☆☆☆☆☆☆\n");
	 printf("\n");
	 printf("\t\t※※※					   ※※※\n");
	 printf("\n");
     printf("\t\t※※※       ◆◇◆◇登陆成功！◆◇◆◇    ※※※\n");
	 printf("\n"); 
	 printf("\t\t※※※					   ※※※\n");
	 printf("\n");
	 printf("\t\t☆☆☆☆★★★☆☆☆☆☆☆☆☆☆★★★☆☆☆☆☆☆\n");
	 Sleep(3000);
	 while(1)
	 {
		 system("color 3e");
		 system("cls");
		 printf("                   *****************************************\n");
		 printf("                   *                                       *\n");
		 printf("                   *                                       *\n");
		 printf("                   *                菜   单                *\n");
		 printf("                   *                                       *\n");
		 printf("                   *                                       *\n");
		 printf("                   *		1：录入新学生成绩	   *\n");
		 printf("                   *                                       *\n");
		 printf("                   *		2：修改学生成绩		   *\n");
		 printf("                   *                                       *\n");
		 printf("                   *		3：删除学生成绩		   *\n");
		 printf("                   *                                       *\n");
		 printf("                   *		4：查找学生成绩		   *\n");
		 printf("                   *                                       *\n");
		 printf("                   *		5：统计学生成绩		   *\n");
		 printf("                   *                                       *\n");
		 printf("                   *		0：退出系统		   *\n");
		 printf("                   *                                       *\n");
		 printf("                   *****************************************\n");
		 printf("\n");                                                                          
		 printf("\n");
		 printf("\t\t\t\t请选择操作！\n");
		 printf("\t\t\t\t");
		 ch=getchar();	    
		 switch(ch)		    
		 {				    
		     case'1':
				 New_Student_Grade();
				  break;	    
			 case'2':
				 Amend_Student_Grade();
				 break;
			 case'3':
				 Remove_student_Grade();
				 break;
			 case'4':
				 Sreach_Student_Grade();
				 break;
			 case'5':
				Statistics_Student_Grade();
				 break;
			 case'0':
				 Exit_System();
				 break;			
		 }
	 }
}

int main(int argc, char* argv[])//主函数。
{
	 char ch;
	 boolean wflag=true;
	 system("color 3e");
	 
	 while(wflag){
		 printf("\n"); 
		 printf("\n"); 
		 printf("\t\t☆☆☆☆★★★☆☆☆☆☆☆☆☆☆★★★☆☆☆☆☆☆\n");
		 printf("\n");
		 printf("\t\t※※※					   ※※※\n");
		 printf("\n");
		 printf("\t\t※※※   欢迎使用学生信息及成绩管理系统    ※※※\n");
		 printf("\n"); 
		 printf("\t\t※※※					   ※※※\n");
		 printf("\n");
		 printf("\t\t☆☆☆☆★★★☆☆☆☆☆☆☆☆☆★★★☆☆☆☆☆☆\n");
		 printf("\n");
		 printf("\n");
		 //printf("\t\t(以游客的身份进入系统，请输入用户名：yk;密码：123 )\n");
		 printf("                   *****************************************\n");
		 printf("                   *                                       *\n");
		 printf("                   *                                       *\n");
		 printf("                   *                菜   单                *\n");
		 printf("                   *                                       *\n");
		 printf("                   *                                       *\n");
		 printf("                   *		1：登录系统	   *\n");
		 printf("                   *                                       *\n");
		 printf("                   *		2：注册		   *\n");
		 printf("                   *                                       *\n");
		 printf("                   *****************************************\n");
		 printf("\n");                                                                          
		 printf("\n");
		 printf("\t\t\t\t请选择操作: ");
		 printf("\t\t");
		 ch=getchar();
		
		 switch(ch){				    
			  case'1':
				  if(login()){
					  showMainMenu();
					  wflag=false;
				  }else{
					  printf("\t\t\t\t登录失败，按任意键返回！");
					  getch();
				  }
				  break;
			  case'2':
				  if(regist()){
					  printf("\t\t\t\t注册成功，按任意键返回！");
					  getch();

				  }else{
					  printf("\t\t\t\t注册失败，按任意键返回！");
					  getch();
				  }
				  break;
		 }
	 }	 
	return 0;
}
