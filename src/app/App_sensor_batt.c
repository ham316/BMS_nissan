/*
 * App_Sensor_batt.c
 *
 *  Created on: 2023. 7. 20.
 *      Author: USER
 */
#include "App_sensor_batt.h"


#define BCC_12V_DEVICE_NUM 1
#define WINDOW_SIZE 50


/*========== Static Constant and Variable Definitions =======================*/

/*========== Extern Constant and Variable Definitions =======================*/
CURRENT_STATUSt   g_Current;

/*========== Static Function Prototypes =====================================*/
static float Sensor_AN3_CellvTemperatureMeasure(void);
static float Sensor_AN1_CellvTemperatureMeasure(void);
static float Sensor_AN2_CellvTemperatureMeasure(void);
static float Sensor_AN4_CellvTemperatureMeasure(void);

/*========== Static Function Implementations ================================*/

/*========== Extern Function Implementations ================================*/
uint16_t g_measureMc33772[BCC_MEAS_CNT];
uint16_t g_measureCellV_Max, g_measureCellV_Min;

uint32_t testu16tempStack;
int32_t g_u32PrimeCurr;
uint32_t max_CellV, min_CellV;


float temperature_temp;
float temperature_temp_ADC2410;
float buffer[WINDOW_SIZE];

static float temperature_33772_0;
static float temperature_33772_1;
static float temperature_33772_2;
static float temperature_33772_3;

/* FET temperature through 2410 */
const float voltageToTempTable2410[][2] = {
		{0.08, -30},
		{0.11, -25},
		{0.14, -20},
		{0.18, -15},
		{0.23, -10},
		{0.29, -5},
		{0.36, 0},
		{0.45, 5},
		{0.55, 10},
		{0.67, 15},
		{0.82, 20},
		{0.98, 25},
		{1.17, 30},
		{1.39, 35},
		{1.64, 40},
		{1.92, 45},
};

/* FET temperature through analog read */
const float voltageToTempTable[][2] = {
		{0.21699374		,150 },
		{0.221363317	,149 },
		{0.225724918	,148 },
		{0.230279309	,147 },
		{0.234891804	,146 },
		{0.239628691	,145 },
		{0.244489202	,144 },
		{0.249472552	,143 },
		{0.254511703	,142 },
		{0.259738449	,141 },
		{0.265085577	,140 },
		{0.270486444	,139 },
		{0.276071915	,138 },
		{0.281840637	,137 },
		{0.287660601	,136 },
		{0.29366167		,135 },
		{0.299842406	,134 },
		{0.306136536	,133 },
		{0.312607707	,132 },
		{0.319189945	,131 },
		{0.325946496	,130 },
		{0.332875772	,129 },
		{0.339976152	,128 },
		{0.347182308	,127 },
		{0.354620104	,126 },
		{0.36222395		,125 },
		{0.370055151	,124 },
		{0.378048449	,123 },
		{0.38620203		,122 },
		{0.394576436	,121 },
		{0.403169109	,120 },
		{0.411977438	,119 },
		{0.420998761	,118 },
		{0.43023037		,117 },
		{0.43966951		,116 },
		{0.449374289	,115 },
		{0.459280429	,114 },
		{0.469445407	,113 },
		{0.47986546		,112 },
		{0.490536759	,111 },
		{0.501455411	,110 },
		{0.512676688	,109 },
		{0.524136751	,108 },
		{0.535831517	,107 },
		{0.547873455	,106 },
		{0.560198485	,105 },
		{0.572801375	,104 },
		{0.58567682		,103 },
		{0.598933389	,102 },
		{0.612450317	,101 },
		{0.626334611	,100 },
		{0.640634416	,99  },
		{0.655285218	,98  },
		{0.670334148	,97  },
		{0.685662441	,96  },
		{0.701426115	,95  },
		{0.717506581	,94  },
		{0.734002509	,93  },
		{0.75084983		,92  },
		{0.768144082	,91  },
		{0.785820526	,90  },
		{0.80376427		,89  },
		{0.822120642	,88  },
		{0.840927718	,87  },
		{0.860171194	,86  },
		{0.879836648	,85  },
		{0.900008441	,84  },
		{0.92057112		,83  },
		{0.941606885	,82  },
		{0.963145897	,81  },
		{0.985121332	,80  },
		{1.007702785	,79  },
		{1.030726844	,78  },
		{1.054311245	,77  },
		{1.078340908	,76  },
		{1.102928535	,75  },
		{1.128047739	,74  },
		{1.153672112	,73  },
		{1.179818204	,72  },
		{1.206500273	,71  },
		{1.233730269	,70  },
		{1.2613945		,69  },
		{1.289627326	,68  },
		{1.318393954	,67  },
		{1.347738283	,66  },
		{1.377622229	,65  },
		{1.408083924	,64  },
		{1.439119415	,63  },
		{1.470722568	,62  },
		{1.502921089	,61  },
		{1.535667343	,60  },
		{1.569468268	,59  },
		{1.603837663	,58  },
		{1.638721923	,57  },
		{1.674198629	,56  },
		{1.710208031	,55  },
		{1.746722802	,54  },
		{1.783775091	,53  },
		{1.821360458	,52  },
		{1.859470544	,51  },
		{1.89806494		,50  },
		{1.937157682	,49  },
		{1.976729711	,48  },
		{2.016784972	,47  },
		{2.057270705	,46  },
		{2.098208571	,45  },
		{2.139564036	,44  },
		{2.181300415	,43  },
		{2.223447172	,42  },
		{2.265935975	,41  },
		{2.308763931	,40  },
		{2.351818677	,39  },
		{2.395154988	,38  },
		{2.43881402		,37  },
		{2.482730793	,36  },
		{2.526895017	,35  },
		{2.571272439	,34  },
		{2.615858747	,33  },
		{2.66060948		,32  },
		{2.705508803	,31  },
		{2.750504482	,30  },
		{2.795671737	,29  },
		{2.840858576	,28  },
		{2.886032269	,27  },
		{2.931143591	,26  },
		{2.976190476	,25  },
		{3.021127375	,24  },
		{3.065929065	,23  },
		{3.110554774	,22  },
		{3.154991562	,21  },
		{3.199200233	,20  },
		{3.243257208	,19  },
		{3.287058729	,18  },
		{3.330583706	,17  },
		{3.37378931		,16  },
		{3.416653084	,15  },
		{3.459153985	,14  },
		{3.501251895	,13  },
		{3.542923752	,12  },
		{3.584153345	,11  },
		{3.624901418	,10  },
		{3.665085709	,9   },
		{3.704737233	,8   },
		{3.743839271	,7   },
		{3.782365792	,6   },
		{3.820308732	,5   },
		{3.857638201	,4   },
		{3.894341304	,3   },
		{3.930403898	,2   },
		{3.965810926	,1   },
		{4.00054676		,0   },
		{4.034724371	,-1  },
		{4.068212338	,-2  },
		{4.101004759	,-3  },
		{4.133088728	,-4  },
		{4.164459036	,-5  },
		{4.195108151	,-6  },
		{4.225034133	,-7  },
		{4.254230596	,-8  },
		{4.282695882	,-9  },
		{4.310431548	,-10 },
		{4.337306893	,-11 },
		{4.363453229	,-12 },
		{4.388872812	,-13 },
		{4.413569653	,-14 },
		{4.437547974	,-15 },
		{4.460812999	,-16 },
		{4.483371397	,-17 },
		{4.50523145		,-18 },
		{4.526401052	,-19 },
		{4.546888389	,-20 },
		{4.566750938	,-21 },
		{4.585950068	,-22 },
		{4.60449618		,-23 },
		{4.622400114	,-24 },
		{4.639673247	,-25 },
		{4.656327863	,-26 },
		{4.672376312	,-27 },
		{4.687831392	,-28 },
		{4.702705988	,-29 },
		{4.717013561	,-30 },
		{4.730786041	,-31 },
		{4.744017347	,-32 },
		{4.756721638	,-33 },
		{4.768912475	,-34 },
		{4.780604113	,-35 },
		{4.79181018		,-36 },
		{4.802544848	,-37 },
		{4.812821919	,-38 },
		{4.82265536		,-39 },
		{4.832058957	,-40 },
};

/* 33772 */
const float voltageToTempTable_33772[][2] =
		{
		{ 0.3965718		, 120 },
		{ 0.40552958	, 119 },
		{ 0.41476177	, 118 },
		{ 0.42414169	, 117 },
		{ 0.433789954	, 116 },
		{ 0.443702929	, 115 },
		{ 0.45381612	, 114 },
		{ 0.464187089	, 113 },
		{ 0.474751777	, 112 },
		{ 0.485627033	, 111 },
		{ 0.496748387	, 110 },
		{ 0.508171165	, 109 },
		{ 0.519831335	, 108 },
		{ 0.531783475	, 107 },
		{ 0.544022437	, 106 },
		{ 0.55654299	, 105 },
		{ 0.569397568	, 104 },
		{ 0.58252238	, 103 },
		{ 0.595969016	, 102 },
		{ 0.609730902	, 101 },
		{ 0.623857698	, 100 },
		{ 0.63828559	, 99  },
		{ 0.653285605	, 98  },
		{ 0.668237992	, 97  },
		{ 0.683635902	, 96  },
		{ 0.699468758	, 95  },
		{ 0.715725806	, 94  },
		{ 0.732396134	, 93  },
		{ 0.749468684	, 92  },
		{ 0.76640518	, 91  },
		{ 0.784252945	, 90  },
		{ 0.802469136	, 89  },
		{ 0.821042281	, 88  },
		{ 0.839960847	, 87  },
		{ 0.859717487	, 86  },
		{ 0.879287359	, 85  },
		{ 0.899662325	, 84  },
		{ 0.920326374	, 83  },
		{ 0.941752208	, 82  },
		{ 0.963433456	, 81  },
		{ 0.985832349	, 80  },
		{ 1.008452688	, 79  },
		{ 1.031746032	, 78  },
		{ 1.055226824	, 77  },
		{ 1.079335793	, 76  },
		{ 1.104044918	, 75  },
		{ 1.129326047	, 74  },
		{ 1.154716128	, 73  },
		{ 1.181062563	, 72  },
		{ 1.207896498	, 71  },
		{ 1.235189901	, 70  },
		{ 1.262914926	, 69  },
		{ 1.291448517	, 68  },
		{ 1.32034632	, 67  },
		{ 1.349973162	, 66  },
		{ 1.379897785	, 65  },
		{ 1.410472973	, 64  },
		{ 1.441653585	, 63  },
		{ 1.473394876	, 62  },
		{ 1.505652621	, 61  },
		{ 1.53873562	, 60  },
		{ 1.571889494	, 59  },
		{ 1.606109004	, 58  },
		{ 1.640648157	, 57  },
		{ 1.675466901	, 56  },
		{ 1.711162701	, 55  },
		{ 1.74734526	, 54  },
		{ 1.783957624	, 53  },
		{ 1.821241586	, 52  },
		{ 1.859122402	, 51  },
		{ 1.897527147	, 50  },
		{ 1.936108858	, 49  },
		{ 1.975627113	, 48  },
		{ 2.015187429	, 47  },
		{ 2.055512254	, 46  },
		{ 2.096250747	, 45  },
		{ 2.13732424	, 44  },
		{ 2.179125529	, 43  },
		{ 2.221087045	, 42  },
		{ 2.263361236	, 41  },
		{ 2.306077173	, 40  },
		{ 2.349341233	, 39  },
		{ 2.392638037	, 38  },
		{ 2.436477418	, 37  },
		{ 2.480548351	, 36  },
		{ 2.524752475	, 35  },
		{ 2.569345153	, 34  },
		{ 2.614035088	, 33  },
		{ 2.659047094	, 32  },
		{ 2.704098859	, 31  },
		{ 2.749238713	, 30  },
		{ 2.794642278	, 29  },
		{ 2.840035576	, 28  },
		{ 2.885440637	, 27  },
		{ 2.930866602	, 26  },
		{ 2.976190476	, 25  },
		{ 3.020954598	, 24  },
		{ 3.06708357	, 23  },
		{ 3.112159911	, 22  },
		{ 3.157181572	, 21  },
		{ 3.202009519	, 20  },
		{ 3.246518824	, 19  },
		{ 3.290598291	, 18  },
		{ 3.334149927	, 17  },
		{ 3.377862595	, 16  },
		{ 3.421541318	, 15  },
		{ 3.464317977	, 14  },
		{ 3.507462687	, 13  },
		{ 3.549488055	, 12  },
		{ 3.590965603	, 11  },
		{ 3.63234111	, 10  },
		{ 3.672911788	, 9   },
		{ 3.713096139	, 8   },
		{ 3.752751284	, 7   },
		{ 3.791755508	, 6   },
		{ 3.830006882	, 5   },
		{ 3.867798868	, 4   },
		{ 3.904991948	, 3   },
		{ 3.941469489	, 2   },
		{ 3.977443609	, 1   },
		{ 4.012489108	, 0   },
		{ 4.046818054	, -1  },
		{ 4.0805841		, -2  },
		{ 4.113660063	, -3  },
		{ 4.14594323	, -4  },
		{ 4.177353012	, -5  },
		{ 4.208197485	, -6  },
		{ 4.238180596	, -7  },
		{ 4.267399267	, -8  },
		{ 4.295774648	, -9  },
		{ 4.323517708	, -10 },
		{ 4.35052531	, -11 },
		{ 4.376718607	, -12 },
		{ 4.402250352	, -13 },
		{ 4.426934097	, -14 },
		{ 4.450904393	, -15 },
		{ 4.474172595	, -16 },
		{ 4.496669134	, -17 },
		{ 4.518413598	, -18 },
		{ 4.539482595	, -19 },
		{ 4.55987055	, -20 },
		{ 4.579520158	, -21 },
		{ 4.598535837	, -22 },
		{ 4.616858238	, -23 },
		{ 4.634526497	, -24 },
		{ 4.651532233	, -25 },
		{ 4.667903887	, -26 },
		{ 4.68372093	, -27 },
		{ 4.698848539	, -28 },
		{ 4.713322091	, -29 },
		{ 4.72734563	, -30 },
		{ 4.740853659	, -31 },
		{ 4.753748099	, -32 },
		{ 4.766162311	, -33 },
		{ 4.777922926	, -34 },
		{ 4.789343247	, -35 },
		{ 4.800117578	, -36 },
		{ 4.810479376	, -37 },
		{ 4.820485744	, -38 },
		{ 4.829914957	, -39 },
		{ 4.839015152	, -40 },
		{ 4.847601972	, -41 },
		{ 4.855871132	, -42 },
		{ 4.863727455	, -43 },
		{ 4.871212121	, -44 },
		{ 4.878354204	, -45 },
		{ 4.885173928	, -46 },
		{ 4.891616194	, -47 },
		{ 4.897775105	, -48 },
		{ 4.903600794	, -49 },
		{ 4.909163772	, -50 },
};



/* 2410 */
float measureTemperature(float voltage) {
    /*  Calculate the size of the table */
    int tableSize = sizeof(voltageToTempTable) / sizeof(voltageToTempTable[0]);

    /*  Check and change the maximum and minimum values for input values */
	if (voltage < voltageToTempTable[0][0]) {
		voltage = voltageToTempTable[0][0];
	} else if (voltage > voltageToTempTable[tableSize - 1][0]) {
		voltage = voltageToTempTable[tableSize - 1][0];
	}
    /*  Find the closest two values in the table */
    int index = 0;
    while (index < tableSize - 1 && voltage > voltageToTempTable[index + 1][0]) {
        index++;
    }

    /*  Interpolate to calculate the temperature value */
    float voltage1 = voltageToTempTable[index][0];
    float temp1 = voltageToTempTable[index][1];
    float voltage2 = voltageToTempTable[index + 1][0];
    float temp2 = voltageToTempTable[index + 1][1];

    float temperature = temp1 + (voltage - voltage1) * (temp2 - temp1) / (voltage2 - voltage1);
    return temperature;
}

float measureTemperature33772(float voltage) {
    /*  Calculate the size of the table */
    int tableSize = sizeof(voltageToTempTable_33772) / sizeof(voltageToTempTable_33772[0]);

    /*  Check and change the maximum and minimum values for input values */
	if (voltage < voltageToTempTable_33772[0][0]) {
		voltage = voltageToTempTable_33772[0][0];
	} else if (voltage > voltageToTempTable_33772[tableSize - 1][0]) {
		voltage = voltageToTempTable_33772[tableSize - 1][0];
	}

    /*  Find the closest two values in the table */
    int index = 0;
    while (index < tableSize - 1 && voltage > voltageToTempTable_33772[index + 1][0]) {
        index++;
    }

    /*  Interpolate to calculate the temperature value */
    float voltage1 = voltageToTempTable_33772[index][0];
    float temp1 = voltageToTempTable_33772[index][1];
    float voltage2 = voltageToTempTable_33772[index + 1][0];
    float temp2 = voltageToTempTable_33772[index + 1][1];

    float temperature = temp1 + (voltage - voltage1) * (temp2 - temp1) / (voltage2 - voltage1);
    return temperature;
}

void App_CellvMeasure(void)
{
	PK_MASTERt* pkm = &ga_pkStore.master;
	uint32_t tempCellv[4];
	uint32_t tempCellv_temp[4];
	int32_t u32tempCurr;
	int32_t u32tempCurr_temp;

	App_doMeasurements(BCC_12V_DEVICE_NUM, g_measureMc33772);

	tempCellv_temp[0] = APP_BCC_GET_VOLT(g_measureMc33772[BCC_MSR_CELL_VOLT1]);
	tempCellv_temp[1] = APP_BCC_GET_VOLT(g_measureMc33772[BCC_MSR_CELL_VOLT2]);
	tempCellv_temp[2] = APP_BCC_GET_VOLT(g_measureMc33772[BCC_MSR_CELL_VOLT5]);
	tempCellv_temp[3] = APP_BCC_GET_VOLT(g_measureMc33772[BCC_MSR_CELL_VOLT6]);

	size_t size = sizeof(tempCellv_temp) / sizeof(tempCellv_temp[0]);

	tempCellv[0] = tempCellv_temp[0]*( ga_pkStore.flashset.PackOffset[EPACK_C1][1] * 0.0001f );
	tempCellv[1] = tempCellv_temp[1]*( ga_pkStore.flashset.PackOffset[EPACK_C2][1] * 0.0001f );
	tempCellv[2] = tempCellv_temp[2]*( ga_pkStore.flashset.PackOffset[EPACK_C3][1] * 0.0001f);
	tempCellv[3] = tempCellv_temp[3]*( ga_pkStore.flashset.PackOffset[EPACK_C4][1] * 0.0001f );

	tempCellv[0] += ( ga_pkStore.flashset.PackOffset[EPACK_C1][0] * 100.0f );
	tempCellv[1] += ( ga_pkStore.flashset.PackOffset[EPACK_C2][0] * 100.0f );
	tempCellv[2] += ( ga_pkStore.flashset.PackOffset[EPACK_C3][0] * 100.0f );
	tempCellv[3] += ( ga_pkStore.flashset.PackOffset[EPACK_C4][0] * 100.0f );

	max_CellV = Uitl_FindMaxU32(tempCellv, size);
	min_CellV = Uitl_FindMinU32(tempCellv, size);
	pkm->cv_max = (uint16_t)(max_CellV * 0.01f);
	pkm->cv_min = (uint16_t)(min_CellV * 0.01f);
	pkm->cv_avg = (uint16_t)(((tempCellv[0]+tempCellv[1]+tempCellv[2]+tempCellv[3]) * 0.25f) * 0.01f);

	/* pkm->Pack_V1.CellStack = (uint16_t)(APP_BCC_GET_STACK_VOLT(g_measureMc33772[BCC_MSR_STACK_VOLT])/1000.0); */
	pkm->Pack_V1.CellStack = (uint16_t)((float)(tempCellv[0]+tempCellv[1]+tempCellv[2]+tempCellv[3]) * 0.001f);
	pkm->Pack_V1.CellStack += ga_pkStore.flashset.PackOffset[EPACK_C_STACK_V][0] * 0.1f;

	for (uint8_t ii = 0; ii < 4; ++ii)
	{
		pkm->Cell_V._values[ii] = (uint16_t)(tempCellv[ii] * 0.01f);
	}

	/* ## ���� ## >> ���� 10mA���� �ε� �ϴ�. 0.1mohm �̹Ƿ�?? */
	/* 33772 current sensor resistance is 0.1mohm */
	u32tempCurr_temp = APP_BCC_GET_ISENSE_AMP(RSHUNT, g_measureMc33772[BCC_MSR_ISENSE1], g_measureMc33772[BCC_MSR_ISENSE2]);
	/*  1A= 0.0076V(=>1V = 131.5789473684 A), 0V = 0A */
	/*  ADC_max(5V) / 4095(12bit) = 0.00122100122100122V/bit */
	/*  ADC_Factor = 0.004883, VolPhy=1.315789 */
	u32tempCurr = u32tempCurr_temp*(ga_pkStore.flashset.PackOffset[EPACK_CURRENT1][1] * 0.0001f);
//	u32tempCurr = u32tempCurr_temp*(ga_pkStore.flashset.PackOffset[EPACK_CURRENT1][1] * 0.0000001f);
	u32tempCurr += (ga_pkStore.flashset.PackOffset[EPACK_CURRENT1][0] * 0.01f);

	pkm->Current.First = u32tempCurr; /* Charging is (+), Discharging is (-); //- ���ϴ��� ������. �ι� ���ٱ淡... */

	/* ���� ���� */
	g_Current.current = u32tempCurr * 0.01f;  /* 10mA -> 0.01A�� ��ȯ (A������ ��ȯ)*/
	if( g_Current.current >= 0.0f)
	{
		g_Current.sum_charge += g_Current.current * 0.01f / 3600.0f;                //0.01 => 10ms / 1000ms, 3600.0 => 1Ah;
		g_Current.status = E_CHARGE_STATUS_CHARGE;
	}
	else if(g_Current.current < 0)
	{
		g_Current.sum_discharge += g_Current.current * -1.0f * 0.01f / 3600.0f;     //0.01 => 10ms / 1000ms, 3600.0 => 1Ah;
		g_Current.status = E_CHARGE_STATUS_DISCHARGE;
	}
	else
	{
		g_Current.status = E_CHARGE_STATUS_IDLE;
	}

	/* COULOMB ��� �Ҷ� */
/* 	resVal = BCC_GET_ISENSE_AMP(DEMO_RSHUNT, measurements[BCC_MSR_ISENSE1], */
/* 	                measurements[BCC_MSR_ISENSE2]); */
/* 	int32_t coulomb_cnt = BCC_GET_COULOMB_CNT(g_measureMc33772[BCC_MSR_COULOMB_CNT1],g_measureMc33772[BCC_MSR_COULOMB_CNT2]); */
/* 	printlog("\t %ld \r\n", coulomb_cnt); */
}

extern void AppSensor_CurrentSumClear(void)
{
	g_Current.sum_charge    = 0.0f;
	g_Current.sum_discharge = 0.0f;
}

void Sensor_CellvMeasure_Uart(void)
{
	doMeasurements(BCC_12V_DEVICE_NUM);
}

int16_t Sensor_CellvTemperatureMeasure(void)
{
	int16_t temperature;
	temperature = (int16_t)(float)((g_measureMc33772[BCC_MSR_AN3]/ 32767.0) * 5.0 * 1000);/* Unit mv */
	return temperature;
}

static float Sensor_AN3_CellvTemperatureMeasure(void)
{
	float temperature_Voltage_AN3;

	temperature_Voltage_AN3 = (float)((g_measureMc33772[BCC_MSR_AN3]/ 32767.0) * 5.0);
	temperature_Voltage_AN3 = measureTemperature33772(temperature_Voltage_AN3);

	temperature_33772_1 = temperature_Voltage_AN3;
	return temperature_33772_1;
}

static float Sensor_AN1_CellvTemperatureMeasure(void)
{
	float temperature_Voltage_AN1;

	temperature_Voltage_AN1 = (float)((g_measureMc33772[BCC_MSR_AN1] / 32767.0) * 5.0);
	temperature_Voltage_AN1 = measureTemperature33772(temperature_Voltage_AN1);

	temperature_33772_0 = temperature_Voltage_AN1;
	return temperature_33772_0;
}

static float Sensor_AN2_CellvTemperatureMeasure(void)
{
	float temperature_Voltage_AN2;

	temperature_Voltage_AN2 = (float)((g_measureMc33772[BCC_MSR_AN2] / 32767.0) * 5.0);
	temperature_Voltage_AN2 = measureTemperature33772(temperature_Voltage_AN2);

	temperature_33772_2 = temperature_Voltage_AN2;
	return temperature_33772_2;
}

static float Sensor_AN4_CellvTemperatureMeasure(void)
{
	float temperature_Voltage_AN4;

	temperature_Voltage_AN4 = (float)((g_measureMc33772[BCC_MSR_AN4] / 32767.0) * 5.0);
	temperature_Voltage_AN4 = measureTemperature33772(temperature_Voltage_AN4);

	temperature_33772_3 = temperature_Voltage_AN4;
	return temperature_33772_3;
}


float App_Temperature_read_FET(void)/* FET temperature sensor read */
{
	/* temperature direct read from sensor */
	temperature_temp = (float)((g_measureAnalog[ADC_IDX_FET_TEMPERATURE]/ 4095.0) * 5.0);
	temperature_temp = measureTemperature(temperature_temp);

	return temperature_temp;
}

int32_t App_IC_Temperature_read(void)
{
	return APP_BCC_GET_IC_TEMP_C(g_measureMc33772[BCC_MSR_ICTEMP]);
}

void Temperature_Cell_measure(void)
{
	PK_MASTERt* pkm = &ga_pkStore.master;

	pkm->Cell_T.t0 = (int16_t)(Sensor_AN1_CellvTemperatureMeasure() * 100.0f);
	pkm->Cell_T.t1 = (int16_t)(Sensor_AN3_CellvTemperatureMeasure() * 100.0f);
	pkm->Cell_T.t2 = (int16_t)(Sensor_AN2_CellvTemperatureMeasure() * 100.0f);
	pkm->Cell_T.t3 = (int16_t)(Sensor_AN4_CellvTemperatureMeasure() * 100.0f);

	/* ++ ���� + ��Ÿ */
	pkm->Cell_T.t0 += (ga_pkStore.flashset.PackOffset[EPACK_T1][0] * 0.01f);
	pkm->Cell_T.t1 += (ga_pkStore.flashset.PackOffset[EPACK_T2][0] * 0.01f);
	pkm->Cell_T.t2 += (ga_pkStore.flashset.PackOffset[EPACK_T1][0] * 0.01f);
	pkm->Cell_T.t3 += (ga_pkStore.flashset.PackOffset[EPACK_T2][0] * 0.01f);

	pkm->ct_max = MAX(pkm->Cell_T.t0, pkm->Cell_T.t1, pkm->Cell_T.t2, pkm->Cell_T.t3);
	pkm->ct_min = MIN(pkm->Cell_T.t0, pkm->Cell_T.t1, pkm->Cell_T.t2, pkm->Cell_T.t3);
	pkm->ct_avg = ((pkm->Cell_T.t0 + pkm->Cell_T.t1+pkm->Cell_T.t2+pkm->Cell_T.t3) * 0.25);

	pkm->Temper.fet = (int16_t)(App_Temperature_read_FET() * 100.0f);
	/* ++ ���� */
	pkm->Temper.fet += (ga_pkStore.flashset.PackOffset[EPACK_FET_T][0] * 0.01f);

	pkm->Temper.bmic = (int16_t)App_IC_Temperature_read();
}

int32_t App_CoulombCounting_read(void)
{
	return BCC_GET_COULOMB_CNT(g_measureMc33772[BCC_MSR_COULOMB_CNT1],g_measureMc33772[BCC_MSR_COULOMB_CNT2]);
}

int32_t App_max_CellV_read(void)
{
	uint32_t temp=0;

	temp = max_CellV;/* unit: uV */

	return temp;
}

int32_t App_min_CellV_read(void)
{
	uint32_t temp=0;

	temp = min_CellV;/* unit: uV */

	return temp;
}


