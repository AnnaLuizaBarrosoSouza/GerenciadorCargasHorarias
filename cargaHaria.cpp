#include<iostream>
#include<cctype> //para usar tolower()
#include<cstring> //para encontrar a linha de parada
#include<ctime> //para obter a data atual

//-- variaveis globais --
  const int limitecaracteres=100;
  //-- para ler data valida --
  const int qtdmeses=12;
  const int diaspormesvet[qtdmeses]={31,28,31,30,31,30,31,31,30,31,30,31};
  //--//--
  
  //-- para ler/imprimir horario valido --
  const int qtdperiodos=3;
  const int divisaoperiodo=2;
  const char periodovet[qtdperiodos][limitecaracteres]={"Manha","Tarde","Noite"};
  //-- // --
  struct Data{
  	int dia;
  	int mes;
  	int ano;
  };
  struct Horario{
  	int hora;
  	int min;
  };
  struct Dia{
  	Horario horariomat[qtdperiodos][divisaoperiodo]; //3x2=6
  };
//-- // --
  //escolher gerar ou unir relatorios
  int escolheroperacao();
    void menuop();
      //VI  
  void trazeroperacao(int escolha);
    void gerarRelatorios();
      //PQD
      void confirmardata(char data[]);
        //PRC
        //V2O
        void pegarDataAtualFormatada(char dataatual[]);
           void pegarDataAtual(struct tm *formatotempo);
           //CDS
        //LD
      void lerDias(Dia diasvet[], int qtddias,int qtdp[]);
        int temhorarionoite();
          //PRC
          //V2O
        void lerhorario(int qtdp, int divisaop, Horario h[][divisaoperiodo]);
           int verificarIntervaloHorario(int qtdp, int divisaop, Horario h[][divisaoperiodo]);
             //VI
             //VI
           int verificarAtualAnteriorHorario(int qtdp, int divisaop,Horario h[][divisaoperiodo]);
             //CDH
      void imprimirDiasArquivosUnicos(Dia diasvet[], int qtddias,int qtdp[], char datarelatorios[]);
        //CDH
        //CMH
    void unirRelatorios();
     //PQD
     //LD
     void unirDiasArquivo(int qtddias, char datarelatorios[]);
       int acumularRelatorios(FILE *arqentrada, FILE *arqresultado);
       //CMH
         Horario lerlinhaArquivo(char linha[limitecaracteres], FILE *arqresultado);
         //CMH
   //-- FUNCOES COMUNS --
   int verificarIntervalo(int item, int min, int max); //VI
     int verificarmin(int item, int min); //VM
   int pegarqtddias(int min, const char pergunta[limitecaracteres]); //PQD
   char pegarespostachar(); //PRC
   int verificar2opcoesChar(char item, char rep1, char rep2); //V2O
   void converterDataString(Data d, char data[]); //CDS
   void lerdata(char data[]); //LD
     int verificaranovalido(int ano);
     //VI
     int verificardiavalido(Data d);
     //CDS
   int calcularDiferencaHorarios(Horario hi, Horario hf); //CDH
     int converterHorariomin(Horario h);
   void converterMinemHorario(int totminutos, Horario *h); //CMH
   //-- // --
  //--//--
int main(){
	int escolha=escolheroperacao();
    trazeroperacao(escolha);
    return 0;
}
int escolheroperacao(){
	int escolha=0;
	menuop();
	while(true){
		printf("Qual operacao? ");
	    scanf("%d",&escolha);
	    
	    int operacaovalida=verificarIntervalo(escolha,1,2);
	    if(operacaovalida==1) break;
	    printf("\nEscolha fora do intervalo. Tente novamente\n");
	}
	return escolha;
}
void menuop(){
	printf("1- Gerar relatorio de carga horaria");
	printf("\n2- Unir relatorios de carga horaria");
	printf("\n");
}
void trazeroperacao(int escolha){
	printf("\n-- OPERACAO %d --\n",escolha);
	switch(escolha){
		case 1:
			gerarRelatorios();
		break;
		case 2:
			unirRelatorios();
		break;
	}
}
void gerarRelatorios(){
	printf("\nInserindo data de inicio do periodo considerado...\n");
	char datarelatorios[limitecaracteres]="";
	confirmardata(datarelatorios);
	
	int qtddias=pegarqtddias(1,"Quantos dias relatar? ");
	
	Dia diasvet[qtddias]={0};
	
	int qtdp[qtddias]={0};
	
	lerDias(diasvet, qtddias, qtdp);
	imprimirDiasArquivosUnicos(diasvet, qtddias, qtdp,datarelatorios);
}
void confirmardata(char data[]){
	char usardataatual='0';
	int charvalido=0;
	while(true){
		printf("Usar data atual como data desejada? [S/N]: ");
	    usardataatual=pegarespostachar();
	    charvalido=verificar2opcoesChar(usardataatual,'s','n');
	    
	    if(charvalido==1) break;
	}
	
	if(usardataatual=='s'){
		pegarDataAtualFormatada(data);
	}else{
		lerdata(data);
	}
}
void pegarDataAtualFormatada(char dataatual[]){
	struct tm formatotempo;
	pegarDataAtual(&formatotempo);
	
	Data d;
	d.dia=formatotempo.tm_mday;
	d.mes=formatotempo.tm_mon;
	d.ano=formatotempo.tm_year;
	
    converterDataString(d,dataatual);
}
void pegarDataAtual(struct tm *formatotempo){
	time_t tempoatual;
	tempoatual=time(NULL);
    struct tm *aux=localtime(&tempoatual);
    *formatotempo=*aux;
    
    formatotempo->tm_mon++;
	formatotempo->tm_year+=1900;
}
void lerDias(Dia diasvet[], int qtddias,int qtdp[]){
	for(int i=0;i<qtddias;i++){
		printf("\n-- DIA %d --"
		"\nForneca os horarios no formato HH:MM\n",i+1);
		qtdp[i]=temhorarionoite();
		for(int j=0;j<qtdp[i];j++){
			for(int k=0;k<divisaoperiodo;k++){
				lerhorario(j,k,diasvet[i].horariomat);
		    }
	    }
    }
}
int temhorarionoite(){
	char horarionoite='0';
	int charvalido=0;
	while(charvalido==0){
		printf("Tem horario da noite? [S/N]: ");
	    horarionoite=pegarespostachar();
	    charvalido=verificar2opcoesChar(horarionoite,'s','n');
	}
	
	if(horarionoite=='n'){
		return qtdperiodos-1;
	}else{
		return qtdperiodos;
	}
}
void lerhorario(int qtdp, int divisaop, Horario h[][divisaoperiodo]){ //qtp=j, divisaop=k
	int hintervalovalido=0, hordemvalido=0;
	while(true){
		printf("%dn horario da %s: ",divisaop+1,periodovet[qtdp]);
	    scanf("%d:%d",&h[qtdp][divisaop].hora,&h[qtdp][divisaop].min);
	    
	    hintervalovalido=verificarIntervaloHorario(qtdp,divisaop,h);
	    hordemvalido=verificarAtualAnteriorHorario(qtdp,divisaop,h);
	    if(hintervalovalido==1 && hordemvalido==1) break;
	}
}
int verificarIntervaloHorario(int qtdp, int divisaop, Horario h[][divisaoperiodo]){
	int validoh=verificarIntervalo(h[qtdp][divisaop].hora,0,23);
	int validom=verificarIntervalo(h[qtdp][divisaop].min,0,59);
	if(validoh==0 || validom==0){
		printf("\nHorario fora do intervalo em hora e/ou min. Tente novamente\n");
		return 0;
	}
	return 1;
}
int verificarAtualAnteriorHorario(int qtdp, int divisaop,Horario h[][divisaoperiodo]){
	Horario horarioanterior;
	if(qtdp==0 && divisaop==0) return 1;
				 if(divisaop==0){
				 	horarioanterior=h[qtdp-1][divisaoperiodo-1];
				 }else{
				 	horarioanterior=h[qtdp][divisaop-1];
				 }
				 int diferenca=calcularDiferencaHorarios(horarioanterior,h[qtdp][divisaop]);
				 if(diferenca<=0){
				 		printf("\nForneca um horario maior que o anterior\n");
				 		return 0;
				 }
				 return 1;
}
void imprimirDiasArquivosUnicos(Dia diasvet[], int qtddias,int qtdp[], char datarelatorios[]){
    printf("\nSalvando periodo iniciado em %s\n",datarelatorios);	
	for(int i=0;i<qtddias;i++){
		FILE *arqsaida;
	    char nomearqsaida[limitecaracteres]="";
	    sprintf(nomearqsaida,"%s_relatorioCHdia%d.txt",datarelatorios,i+1);
	    arqsaida=fopen(nomearqsaida,"w");
		int totdperiodo=0;
		for(int j=0;j<qtdp[i];j++){
			int duracao=calcularDiferencaHorarios(diasvet[i].horariomat[j][0],diasvet[i].horariomat[j][1]);
			totdperiodo+=duracao;
			fprintf(arqsaida,"\t%s",periodovet[j]);
			fprintf(arqsaida,"\tEntrada: %2d:%02d Saida: %2d:%02d",diasvet[i].horariomat[j][0].hora,diasvet[i].horariomat[j][0].min,
			diasvet[i].horariomat[j][1].hora,diasvet[i].horariomat[j][1].min);
			
			Horario hduracao;
			converterMinemHorario(duracao,&hduracao);
			fprintf(arqsaida,"\t%2d:%02d\n",hduracao.hora,hduracao.min);
		}
		Horario htotdperiodo;
		converterMinemHorario(totdperiodo,&htotdperiodo);
		fprintf(arqsaida,"\tDuracao total do dia:\n"
		"\t%2d:%02d",htotdperiodo.hora,htotdperiodo.min);
		fclose(arqsaida);
		printf("\nConteudo salvo em %s",nomearqsaida);
	}
}
// -- comuns --
int verificarIntervalo(int item, int min, int max){
	if(item<min || item>max){
		return 0;
	}
	return 1;
}
int verificarmin(int item, int min){
	if(item<min) return 0;
	return 1;
}
int pegarqtddias(int min, const char pergunta[limitecaracteres]){
	int qtddias=0,valido=0;
	while(true){
		printf("%s",pergunta);
	    scanf("%d",&qtddias);
	    
	    valido=verificarmin(qtddias,min);
	    if(valido==1) break;
	    printf("\nDeh um numero maior ou igual a %d.\n",min);
	}
	return qtddias;
}
char pegarespostachar(){
	char reposta ='0';
	scanf(" %c",&reposta);
	reposta=tolower(reposta);
	return reposta;
}
int verificar2opcoesChar(char item, char rep1, char rep2){
	if(item!=rep1 && item!=rep2){
		printf("\nResponda %c ou %c.\n",rep1,rep2);
		return 0;
	}
	return 1;
}
void converterDataString(Data d, char data[]){
	sprintf(data,"%d-%d-%d", d.dia,d.mes,d.ano);
}
void lerdata(char data[]){
	int ddiavalido=0, dmesvalido=0,danovalido=0;
	Data d;
	while(true){
		printf("Forneca a data desejada no formato DD/MM/AAAA: ");
		scanf("%d/%d/%d",&d.dia,&d.mes,&d.ano);
	    
	    danovalido=verificaranovalido(d.ano);
	    dmesvalido=verificarIntervalo(d.mes,1,12);
	    ddiavalido=verificardiavalido(d);
	    if(ddiavalido==1 && dmesvalido==1 && danovalido==1) break;
	    printf("\nData fora do intervalo em dia,mes e/ou ano. Tente novamente\n");
	}
	
	converterDataString(d,data);
}
int verificaranovalido(int ano){
	struct tm formatotempo;
	pegarDataAtual(&formatotempo);
	int anoatual=formatotempo.tm_year+1900;
	return verificarIntervalo(ano,1900,anoatual);
}
int verificardiavalido(Data d){
	int fimdiames=0;
	if(d.ano%4==0 && d.mes==2){
		fimdiames=29;
	}else{
		fimdiames=diaspormesvet[d.mes-1];
	}
	
	return verificarIntervalo(d.dia,1,fimdiames);
}
int calcularDiferencaHorarios(Horario hi, Horario hf){
	int mini=converterHorariomin(hi),
	minf=converterHorariomin(hf);
	
	return minf-mini;
}
int converterHorariomin(Horario h){
	int minutos=h.hora*60+h.min;
	return minutos;
}
void converterMinemHorario(int totminutos, Horario *h){
	h->hora=(totminutos)/60;
	h->min=(totminutos)%60;
}
//-- // --
void unirRelatorios(){
	printf("\nInserindo data de inicio do periodo considerado...\n");
	char datarelatorios[limitecaracteres]="";
	lerdata(datarelatorios);
	
	int qtddias=pegarqtddias(2,"Quantos dias foram relatados? ");
	
	unirDiasArquivo(qtddias,datarelatorios);
}
void unirDiasArquivo(int qtddias, char datarelatorios[]){
	printf("\nSelecionando periodo iniciado em %s...\n",datarelatorios);
	FILE *arqresultado;
	char nomearqresultado[limitecaracteres]="";
	sprintf(nomearqresultado,"%s_SomatoriodeRelatorios%dDias.txt",datarelatorios,qtddias);
	arqresultado=fopen(nomearqresultado,"w");
	
	int totddia=0;
	fprintf(arqresultado,"\tPeriodo \tEntrada \tSaida \tDuracao\n");
	for(int i=0;i<qtddias;i++){
		FILE *arqentrada;
	    char nomearqentrada[limitecaracteres]="";
	    sprintf(nomearqentrada,"%s_relatorioCHdia%d.txt",datarelatorios,i+1);
	    arqentrada=fopen(nomearqentrada,"r");
	    if(arqentrada==NULL){
	    	printf("\nArquivo %s nao encontrado\n",nomearqentrada);
	    	continue; //ignora
		}
		fprintf(arqresultado,"\t------------------- DIA %d -------------------\n",i+1);
		int totdperiodo=acumularRelatorios(arqentrada,arqresultado);
		
		totddia+=totdperiodo;
		fclose(arqentrada);
		printf("\nConteudo carregado de %s\n",nomearqentrada);
    }
    Horario htotddia;
	converterMinemHorario(totddia,&htotddia);
	fprintf(arqresultado,"\t\t\t  -- \\ --\n"
	"\tDuracao total dos %d dias: %2d:%02d",qtddias,htotddia.hora,htotddia.min);
    fclose(arqresultado);
	printf("\nConteudo salvo em %s",nomearqresultado);
}
int acumularRelatorios(FILE *arqentrada, FILE *arqresultado){
	char linha[limitecaracteres]="";
		
		int totdperiodo=0;
		while(fscanf(arqentrada,"	%[^\n]\n",linha)!=EOF){
			if(strcmp(linha,"Duracao total do dia:")==0) break;
			Horario hduracao=lerlinhaArquivo(linha,arqresultado);
			
		    int duracao=converterHorariomin(hduracao);
		    totdperiodo+=duracao;
		}
		Horario htotdperiodo;
		converterMinemHorario(totdperiodo,&htotdperiodo);
		fprintf(arqresultado,"\tDuracao total do dia: %2d:%02d\n",htotdperiodo.hora,htotdperiodo.min);
		return totdperiodo;
}
Horario lerlinhaArquivo(char linha[limitecaracteres], FILE *arqresultado){
	        char periodo[limitecaracteres]="";
		    Horario h1,h2, hduracao;
			
			sscanf(linha,"%s Entrada: %2d:%02d Saida: %2d:%02d %2d:%02d",
		    periodo,&h1.hora,&h1.min,&h2.hora,&h2.min,&hduracao.hora,&hduracao.min);
		    
		    fprintf(arqresultado,"\t%s \t\t%2d:%02d \t\t%2d:%02d \t%2d:%02d\n",
		    periodo,h1.hora,h1.min,h2.hora,h2.min,hduracao.hora,hduracao.min);
		    return hduracao;
}
