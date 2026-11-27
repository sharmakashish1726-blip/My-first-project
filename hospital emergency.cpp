
#include<stdio.h>
#include<string.h>
#include<ctype.h>
#define MAX 100
struct patient
{
	//patient details
	//data management done by sujal
	int id;
	int age;
	char symptoms[100];
	int severity;
	char name[50];
	char status[20];
	int arrival;
};
struct patient patients[MAX];
int count=0;
int nextid=1;
//storage(an array of patients)
int inputseverity(void)
{
	int s;
	//how many patients are stored
	do
	{
		printf("severity(1=critical,2=emergency,3=urgent,4=less urgent,5=non-urgent):");
		if(scanf("%d",&s)!=1)
		{
			int c;
			while((c=getchar())!='\n'&&c!=EOF)
			{
			}
			if(c==EOF)return 5;
			s=0;
		}
	}
	while(s<1||s>5);
	return s;
}
void registerpatient(void)
{
	if(count==MAX)
	{
		printf("hospital is full!\n");
		return;
	}
struct patient p;
p.id=nextid++;
//patientid:1,2,3
printf("name:");
scanf(" %49[^\n]",p.name);
printf("age:");
scanf("%d",&p.age);
printf("symptoms:");
scanf(" %99[^\n]",p.symptoms);
p.severity=inputseverity();
strcpy(p.status,"waiting"); //every new patient starts at waiting
patients[count]=p;
count++;
printf("registered!patient id=%d\n",p.id);
}
void showpatient(struct patient p) //show one patient's details
{
	printf("\nid :%d\n",p.id);
	printf("name :%s\n",p.name);
	printf("age  :%d\n",p.age);
	printf("symptoms:%s\n",p.symptoms);
	printf("severity:%d\n",p.severity);
	printf("status:%s\n",p.status);
}
int findpatient(int id)//return position in array
{
	int i;
	for(i=0;i<count;i++)
	{
	if(patients[i].id==id)
	
	return i;
	}

return -1;
}

void searchpatient(void)
{
	int id;
	printf("enter patient id:");
	scanf("%d",&id);
	int pos=findpatient(id);
	if(pos==-1)
		printf("patient not found\n");
	else
		showpatient(patients[pos]);
}
void updatepatient(void)
{
	int id,choice;
	printf("enter patient id:");
	scanf("%d",&id);
	int pos=findpatient(id);
	if(pos==-1)
	{
		printf("patient not found\n");
		return;
	}
	printf("1.update symptoms\n2.update severity\n3.update status\nchoice:");
	scanf("%d",&choice);
	if(choice==1)
	{
		printf("new symptoms:");
		scanf(" %99[^\n]",patients[pos].symptoms);
	}
	else if(choice==2)
	{
		patients[pos].severity=inputseverity();
	}
	else if(choice==3)
	{
		int s;
		printf("1=waiting 2=in treatment 3=discharged:");
		scanf("%d",&s);
		if(s==1)
	strcpy(patients[pos].status,"waiting");
		else if(s==2)
	strcpy(patients[pos].status,"in treatment");
		else if(s==3)
	strcpy(patients[pos].status,"discharged");
	}
	printf("updated\n");
}
//display all
void showall(void)
{
	int i;
	if(count==0)
	{
		printf("no patients yet\n");
		return;
	}
	for(i=0;i<count;i++)
		showpatient(patients[i]);
}
int patientmain(void)
{
	int choice;
	do
	{
		printf("\n1.register 2.search 3.update 4.show all 0. exit\nchoice:");
		if(scanf("%d",&choice)!=1)
		{
			int c;
			while((c=getchar())!='\n'&&c!=EOF)
			{
			}
			if(c==EOF)
			break;
			choice=-1;
		}
		if(choice==1)
		registerpatient();
		else if(choice==2)
	searchpatient();
		else if(choice==3)
	updatepatient();
		else if(choice==4)
	showall();
	}
	while(choice!=0);
	return 0;
}

//implementing priority queue (ANJALI)
struct patient queue[MAX];
int qcount=0;
int arrivalno=0;
//add patient in priority queue
void addpatient()
{
	if(qcount>=MAX)
	{
		printf("\nqueue is full!\n");
		return;
	}
	printf("\nenter patient id:");
	scanf("%d",&queue[qcount].id);
	printf("enter patient name:");
	scanf("%s",queue[qcount].name);
	printf("\nenter severity:\n");
	printf("1-critical\n");
	printf("2-emergency\n");
	printf("3-urgent\n");
	printf("4-less urgent\n");
	printf("5-non-urgent\n");
	do
	{
		printf("enter severity:");
		scanf("%d",&queue[qcount].severity);
		if(queue[qcount].severity<1||queue[qcount].severity>5)
		{
			printf("please enter severity between 1 and 5\n");
		}
	}
	while(queue[qcount].severity<1||queue[qcount].severity>5);
	arrivalno++;
	queue[qcount].arrival=arrivalno;
	qcount++;
	printf("\npatient added successfully!\n");
}
//displaying severity name
void showseverity(int severity)
{
	if(severity==1)
		printf("critical");
	else if(severity==2)
		printf("emergency");
	else if(severity==3)
		printf("urgent");
	else if(severity==4)
		printf("less urgent");
	else
		printf("non-urgent");
}
//arrange patients according to priority
void arrangequeue()
{
	int i,j;
	struct patient temp;
	for(i=0;i<qcount;i++)
	{
		for(j=i+1;j<qcount;j++)
		{
			//smaller severity number has higher priority
			//if severity is same,earlier arrival gets higher priority
			if(queue[j].severity<queue[i].severity)
			{
				temp=queue[i];
				queue[i]=queue[j];
				queue[j]=temp;
			}
			else if(queue[j].severity==queue[i].severity)
			{
				if(queue[j].arrival<queue[i].arrival)
				{
					temp=queue[i];
					queue[i]=queue[j];
					queue[j]=temp;
				}
			}
		}
	}
}
	//displaying complete priority queue
	void displayqueue()
	{
		int i;
		if(qcount==0)
		{
			printf("\nno patient in queue\n");
			return;
		}
		arrangequeue();
		printf("\n===========\n");
		printf("	EMERGENCY PRIORITY QUEUE\n");
		printf("==============\n");
		for(i=0;i<qcount;i++)
		{
			printf("\npatient id:%d",queue[i].id);
			printf("\nname:%s",queue[i].name);
			printf("\nseverity:%d(",queue[i].severity);
			showseverity(queue[i].severity);
			printf(")");
			printf("\narrival no:%d\n",queue[i].arrival);
		}
	}
	//show next patient//
void nextpatient()
{
	arrangequeue();
	if(qcount==0)
	{
		printf("\nno patient waiting\n");
		return;
	}
	printf("\n=========\n");
	printf("	next patient\n");
	printf("===========\n");
	printf("patientid:%d\n",queue[0].id);
	printf("name:%s\n",queue[0].name);
	printf("severity:%d(",queue[0].severity);
	showseverity(queue[0].severity);
	printf(")\n");
	printf("arrival no:%d\n",queue[0].arrival);
}
//treat and remove highest priority patient//
void treatpatient()
{
	int i;
	arrangequeue();
	if(qcount==0)
	{
		printf("\nno patient waiting\n");
		return;
	}
	printf("\n============\n");
	printf("patient id:%d\n",queue[0].id);
	printf("name:%s\n",queue[0].name);
	printf("severity:%d(",queue[0].severity);
	showseverity(queue[0].severity);
	printf(")\n");
	printf("arrival no:%d\n",queue[0].arrival);
	//remove first patient.move remaing patients one position towards the front.
	for(i=0;i<qcount-1;i++)
	{
		queue[i]=queue[i+1];
	}
	qcount--;
	printf("\npatient removed from waiting queue\n");
}

//main function
int queuemain()
{
	int choice;
	do
	{
		printf("\n\n================\n");
		printf("emergency hospital priority\n");
		printf("===============\n");
		printf("1.add patient\n");
		printf("2.display priority queue\n");
		printf("3.view next patient\n");
		printf("4.treat next patient\n");
		printf("5.exit\n");
		printf("\nenter your choice:");
		scanf("%d",&choice);
		if(choice==1)
		{
			addpatient();
		}
		else if(choice==2)
		{
			displayqueue();
		}
		else if(choice==3)
		{
			nextpatient();
		}
		else if(choice==4)
		{
			treatpatient();
		}
		else if(choice==5)
		{
			printf("\nprogram ended\n");
		}
		else
		{
			printf("\ninvalid choice!\n");
		}
	}
	while(choice!=5);
	return 0;
}
//resource allocation (kashish)
char resources[6][30]={"bed","doctor","ventilator","oxygencylinder","emergency bed","portable ventilator"};
int total[6]={5,3,2,4,2,2};
int stock[6]={5,3,2,4,2,2};
int allocations[6]={0,0,0,0,0,0};
void display_resources()
{
	int i;
	printf("\navailable hospital resources:\n");
	for(i=0;i<6;i++)
		printf("%s : %d\n",resources[i],stock[i]);
}
void allocate_resource()
{
	int i;
	char name[30];
	printf("enter resource name:");
	scanf(" %29[^\n]",name);
	for(i=0;name[i]!='\0';i++)
		name[i]=tolower((unsigned char)name[i]);
	for(i=0;i<6;i++)
	{
		if(strcmp(name,resources[i])==0)
		{
			if(stock[i]>0)
			{
				stock[i]-=1;
				allocations[i]+=1;
				printf("%s allocated successfully!\n",name);
			}
			else
			{
				printf("resource is not available!\n");
			}
			return;
		}
	}
	printf("invalid resource name!\n");
}
void display_allocations()
{
	int i,any=0;
	printf("\nallocated resources:\n");
	for(i=0;i<6;i++)
	{
		if(allocations[i]>0)
		{
			printf("%s : %d\n",resources[i],allocations[i]);
			any=1;
		}
	}
	if(any==0)
		printf("no resources allocated yet.\n");
}
int resourcemain()
{
	int choice;
	do
	{
		printf("\n---HOSPITAL RESOURCE ALLOCATION---\n");
		printf("1.display resources\n");
		printf("2.allocate resource\n");
		printf("3.display allocations\n");
		printf("4.exit\n");
		printf("enter your choice:");
		scanf("%d",&choice);
		if(choice==1)
			display_resources();
		else if(choice==2)
			allocate_resource();
		else if(choice==3)
			display_allocations();
		else if(choice==4)
			printf("exiting resource allocation system.\n");
		else
			printf("invalid choice! try again\n");
	}
	while(choice!=4);
	return 0;
}

//alternatives (vaishali)
struct hospital{char name[50];
				char phone[15];
				char address[100];
			};
struct hospital hospitals[]={{"city care hospital","9523461166","main road"},{"life support hospital","9988776655","civil lines"},{"emergency medical center","9977664422","hospital road"}};
int hospitalcount=3;
void showalternativehospital()
{
	int i;
	printf("\n========================\n");
	printf("ALTERNATIVE HOSPITAL DETAILS\n");
	printf("================\n");
	for(i=0;i<hospitalcount;i++)
	{
		printf("\nhospitalname:%s",hospitals[i].name);
		printf("\ncontact number:%s",hospitals[i].phone);
		printf("\naddress:%s\n",hospitals[i].address);
	}
	printf("\nplease contact a hospital to confirm availability.\n");
}
int alternativemain()
{
	int choice,available;
	printf("=============\n");
	printf("HOSPITAL EMERGENCY MANAGEMENT\n");
	printf("================\n");
	do
	{
		printf("\nselect required resource:\n");
		printf("1.hospital bed\n");
		printf("2.ambulance\n");
		printf("3.oxygen cylinder\n");
		printf("4.emergency equipment\n");
		printf("5.exit\n");
		printf("\nenter your choice:");
		scanf("%d",&choice);
		if(choice>=1&&choice<=4)
		{
			printf("\nis the required resource available?\n");
			printf("1.yes\n");
			printf("2.no\n");
			printf("enter your choice:");
			scanf("%d",&available);
			if(available==1)
			{
				printf("\nresource is available in your hospital:\n");
				printf("proceed with emergency management.\n");
			}
			else if(available==2)
			{
				switch(choice)
				{
					case 1:
						printf("\nhospital bed is not available!\n");
						break;
					case 2:
						printf("\nambulance is not available!\n");
						break;
					case 3:
						printf("\noxygen cylinder is not available!\n");
						break;
					case 4:
						printf("\nemergency equipment is not available!\n");
						break;
				}
				printf("\nsearching for alternative hospitals..\n");
				showalternativehospital();
			}
			else
			{
				printf("\ninvalid availability choice!\n");
			}
		}
		else if(choice!=5)
		{
			printf("\ninvalid resource choice!\n");
		}
	}
	while(choice!=5);
	printf("\nhospital emergency system closed\n");
	return 0;
}

//main function (calls each member's part)
int main(void)
{
	int choice;
	do
	{
		printf("\n=====HOSPITAL MANAGEMENT SYSTEM=====\n");
		printf("1.patient data management\n");
		printf("2.emergency priority queue\n");
		printf("3.resource allocation\n");
		printf("4.alternative hospitals\n");
		printf("0.exit\n");
		printf("enter your choice:");
		if(scanf("%d",&choice)!=1)
		{
			int c;
			while((c=getchar())!='\n'&&c!=EOF)
			{
			}
			if(c==EOF)
			break;
			choice=-1;
		}
		if(choice==1)
			patientmain();
		else if(choice==2)
			queuemain();
		else if(choice==3)
			resourcemain();
		else if(choice==4)
			alternativemain();
		else if(choice!=0)
			printf("invalid choice!\n");
	}
	while(choice!=0);
	return 0;
}
