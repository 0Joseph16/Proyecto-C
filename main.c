
#include <stdio.h>
#include <stdlib.h>


void capturarDatosEmpleados(int cantTrabajadores, int arrHoras[], float arrPrecios[]);
void calcularNomina(int cantTrabajadores, int arrHoras[], float arrPrecios[], float arrSueldoBruto[], float arrSueldoNeto[], float arrDeduccion[], int arrHorasExtras[], int arrExtras35[], int arrExtras45[], int arrExtras50[], int arrExtras100[]);
void imprimirNomina(int cantTrabajadores, int arrHoras[], float arrPrecios[], float arrSueldoBruto[], float arrSueldoNeto[], float arrDeduccion[], int arrHorasExtras[], int arrExtras35[], int arrExtras45[], int arrExtras50[], int arrExtras100[]);

int main() {
   int totalTrabajadores;


   int arrHorasTrabajadas[20];
   float arrPrecioPorHora[20];

   float arrSueldoBruto[20];
   float arrDeduccion[20];
   float arrSueldoNeto[20];
   int arrHorasExtrasTotales[20];
   int arrHorasExtras35[20];
   int arrHorasExtras45[20];
   int arrHorasExtras50[20];
   int arrHorasExtras100[20];


   do {
      printf("Cantidad de trabajadores: ");
      scanf("%d", &totalTrabajadores);
      if (totalTrabajadores <= 0 || totalTrabajadores > 20) {
         printf("Cantidad debe estar entre 1 y 20\n");
      }
   } while (totalTrabajadores <= 0 || totalTrabajadores > 20);


   capturarDatosEmpleados(totalTrabajadores, arrHorasTrabajadas, arrPrecioPorHora);
   calcularNomina(totalTrabajadores, arrHorasTrabajadas, arrPrecioPorHora, arrSueldoBruto, arrSueldoNeto, arrDeduccion, arrHorasExtrasTotales, arrHorasExtras35, arrHorasExtras45, arrHorasExtras50, arrHorasExtras100);
   imprimirNomina(totalTrabajadores, arrHorasTrabajadas, arrPrecioPorHora, arrSueldoBruto, arrSueldoNeto, arrDeduccion, arrHorasExtrasTotales, arrHorasExtras35, arrHorasExtras45, arrHorasExtras50, arrHorasExtras100);

   system("pause");
   return 0;
}


void capturarDatosEmpleados(int cantTrabajadores, int arrHoras[], float arrPrecios[]) {
   int contador;
   int horastrab;
   float preciohora;

   for (contador = 0; contador < cantTrabajadores; contador++) {
      printf("\nEmpleado %d:\n", contador + 1);


      do {
         printf("Horas trabajadas: ");
         scanf("%d", &horastrab);
         if (horastrab < 30 || horastrab > 80) {
            printf("Horas trabajadas debe estar entre 30 y 80\n");
         }
      } while (horastrab < 30 || horastrab > 80);


      do {
         printf("Pago por hora: ");
         scanf("%f", &preciohora);
         if (preciohora < 100.00 || preciohora > 550.00) {
            printf("Pago por hora debe estar entre 100.00 y 550.00\n");
         }
      } while (preciohora < 100.00 || preciohora > 550.00);


      arrHoras[contador] = horastrab;
      arrPrecios[contador] = preciohora;
   }
}


void calcularNomina(int cantTrabajadores, int arrHoras[], float arrPrecios[], float arrSueldoBruto[], float arrSueldoNeto[], float arrDeduccion[], int arrHorasExtras[], int arrExtras35[], int arrExtras45[], int arrExtras50[], int arrExtras100[]) {
   int contador;


   for (contador = 0; contador < cantTrabajadores; contador++) {
      int horasSemanales = arrHoras[contador];
      float pagoPorHora = arrPrecios[contador];

      float sueldoNormal = 0;
      float sueldoExtra = 0;
      int totalHorasExtra = 0;

      int extras_35 = 0;
      int extras_45 = 0;
      int extras_50 = 0;
      int extras_100 = 0;


      if (horasSemanales <= 44) {
         sueldoNormal = horasSemanales * pagoPorHora;
      } else {
         sueldoNormal = 44 * pagoPorHora;
         totalHorasExtra = horasSemanales - 44;

         int horasPendientes = totalHorasExtra;


         if (horasPendientes > 10) {
            extras_35 = 10;
         } else {
            extras_35 = horasPendientes;
         }
         horasPendientes = horasPendientes - 10;

         if (horasPendientes > 10) {
            extras_45 = 10;
         } else {
            extras_45 = (horasPendientes > 0) ? horasPendientes : 0;
         }
         horasPendientes = horasPendientes - 10;

         if (horasPendientes > 4) {
            extras_50 = 4;
         } else {
            extras_50 = (horasPendientes > 0) ? horasPendientes : 0;
         }
         horasPendientes = horasPendientes - 4;

         extras_100 = (horasPendientes > 0) ? horasPendientes : 0;


         sueldoExtra = (extras_35 * (pagoPorHora * 1.35));
         sueldoExtra = sueldoExtra + (extras_45 * (pagoPorHora * 1.45));
         sueldoExtra = sueldoExtra + (extras_50 * (pagoPorHora * 1.50));
         sueldoExtra = sueldoExtra + (extras_100 * (pagoPorHora * 2.00));
      }

      float sueldoBrutoCalculado = sueldoNormal + sueldoExtra;
      float deduccionCalculada = 0;

      if (sueldoBrutoCalculado > 17000) {
         deduccionCalculada = (4000 * 0.10) + (5000 * 0.15) + ((sueldoBrutoCalculado - 17000) * 0.20);
      } else if (sueldoBrutoCalculado > 12000) {
         deduccionCalculada = (4000 * 0.10) + ((sueldoBrutoCalculado - 12000) * 0.15);
      } else if (sueldoBrutoCalculado > 8000) {
         deduccionCalculada = (sueldoBrutoCalculado - 8000) * 0.10;
      }


      arrSueldoBruto[contador] = sueldoBrutoCalculado;
      arrDeduccion[contador] = deduccionCalculada;
      arrSueldoNeto[contador] = sueldoBrutoCalculado - deduccionCalculada;
      arrHorasExtras[contador] = totalHorasExtra;
      arrExtras35[contador] = extras_35;
      arrExtras45[contador] = extras_45;
      arrExtras50[contador] = extras_50;
      arrExtras100[contador] = extras_100;
   }
}


void imprimirNomina(int cantTrabajadores, int arrHoras[], float arrPrecios[], float arrSueldoBruto[], float arrSueldoNeto[], float arrDeduccion[], int arrHorasExtras[], int arrExtras35[], int arrExtras45[], int arrExtras50[], int arrExtras100[]) {
   int contador;


   int totalHoras = 0;
   int totalHorasExtras = 0;
   float totalSueldoBruto = 0;
   int totalH35 = 0;
   int totalH45 = 0;
   int totalH50 = 0;
   int totalH100 = 0;
   float totalDeduccion = 0;
   float totalSueldoNeto = 0;

   printf("\n\n%65s\n", "Nomina Semanal");
   printf("-----------------------------------------------------------------------------------------------------------------------------------------\n");
   printf("%-10s %-10s %-10s %-10s %-10s %-10s %-10s %-10s %-10s %-10s %-10s\n",
          "Trabajador", "Horas", "Precio", "Horas", "Sueldo", "44-54", "55-64", "65-68", "69+", "Deduccion", "Sueldo");
   printf("%-10s %-10s %-10s %-10s %-10s %-10s %-10s %-10s %-10s %-10s %-10s\n",
          "", "Trabajadas", "Por Hora", "Extras", "Bruto", "35%", "45%", "50%", "100%", "", "Neto");
   printf("-----------------------------------------------------------------------------------------------------------------------------------------\n");


   for (contador = 0; contador < cantTrabajadores; contador++) {
      printf("%-10d %-10d %-10.2f %-10d %-10.2f %-10d %-10d %-10d %-10d %-10.2f %-10.2f\n",
             contador + 1,
             arrHoras[contador],
             arrPrecios[contador],
             arrHorasExtras[contador],
             arrSueldoBruto[contador],
             arrExtras35[contador],
             arrExtras45[contador],
             arrExtras50[contador],
             arrExtras100[contador],
             arrDeduccion[contador],
             arrSueldoNeto[contador]);


      totalHoras += arrHoras[contador];
      totalHorasExtras += arrHorasExtras[contador];
      totalSueldoBruto += arrSueldoBruto[contador];
      totalH35 += arrExtras35[contador];
      totalH45 += arrExtras45[contador];
      totalH50 += arrExtras50[contador];
      totalH100 += arrExtras100[contador];
      totalDeduccion += arrDeduccion[contador];
      totalSueldoNeto += arrSueldoNeto[contador];
   }

   printf("-----------------------------------------------------------------------------------------------------------------------------------------\n");

   printf("%-10s %-10d %-10s %-10d %-10.2f %-10d %-10d %-10d %-10d %-10.2f %-10.2f\n",
          "Total",
          totalHoras,
          "",
          totalHorasExtras,
          totalSueldoBruto,
          totalH35,
          totalH45,
          totalH50,
          totalH100,
          totalDeduccion,
          totalSueldoNeto);
}
