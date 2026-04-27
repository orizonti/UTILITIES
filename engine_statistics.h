#ifndef STAT_ENGINE_H
#define STAT_ENGINE_H

#include "interface_pass_coord.h"
#include "interface_pass_value.h"
#include <math.h>
#include <functional>
#include <QQueue>
#include <QDebug>
#include "debug_output_filter.h"
#include <limits>
static OutputFilter MessageFilter{20};
static OutputFilter MessageFilter2{40};


template<typename T>
class StatisticValue  : public PassValueClass<T>
{
public:
	StatisticValue() { SetSize(10);};
	StatisticValue(int WindowSize) {SetSize(WindowSize);};

	void SetSize(int SizeStat){                   Size = SizeStat;
								StatSample.resize(Size); 
                                CurrentElement = StatSample.begin(); EndPos = StatSample.end(); clear(); };


	std::vector<T> StatSample;

	decltype(StatSample.begin()) CurrentElement = StatSample.begin();
	decltype(StatSample.begin()) EndPos = StatSample.end();

	T ValueMax = -std::numeric_limits<T>::max();
	T ValueMin = std::numeric_limits<T>::max();

	T ValueAvarage = 0;
	T ValueDispersion = 0;

	int Size = 10;
	bool isStatLoaded = false;
	bool isModeSingle = false;

    void reset()
	{ 
	  ValueMax = -std::numeric_limits<T>::max();
	  ValueMin =  std::numeric_limits<T>::max();
	  isStatLoaded = false;
	};

    void clear(){ std::fill(StatSample.begin(), StatSample.end(),0); 
				  CurrentElement = StatSample.begin(); isStatLoaded = false; };


	void setModeSingle(bool OnOff) { isModeSingle = OnOff; }
	bool isLoaded() { return isStatLoaded;};
	bool isValueRising() { return false;};

	    void setValue(T Input) override;
	const T& getValue() override { return ValueAvarage;}

	const T& GetDispersionValue() { return ValueDispersion;};
	const T& GetAvarageValue() {    return ValueAvarage;};
	const T& GetMinValue() {    return ValueMin;};
	const T& GetMaxValue() {    return ValueMax;};
	      T GetRange()    {    return ValueMax - ValueMin;};

	void CalcDispersion();
	void resetOnLoaded() { if(isLoaded()) reset(); }
};

template<typename T>
class StatisticCoord  : public PassCoordClass<T>
{
public:
	StatisticCoord() {SetSize(10); };
	StatisticCoord(int WindowSize) { SetSize(WindowSize); };
	int index = 0;

    void SetSize(int WindowSize) { Size = WindowSize; StatSample.resize(Size); EndPos = StatSample.end(); clear();}
	std::vector<QPair<T,T>> StatSample;
	decltype(StatSample.begin()) CurrentElement = StatSample.begin();
	decltype(StatSample.begin()) EndPos = StatSample.end();

	QPair<T,T> CoordMax{-std::numeric_limits<T>::max(),-std::numeric_limits<T>::max()};
	QPair<T,T> CoordMin{std::numeric_limits<T>::max(),std::numeric_limits<T>::max()};
	QPair<T,T> CoordAvarage{0,0};
	QPair<T,T> CoordDispersion{0,0};
	
	T NormMin = 0;
	T NormMax = 0;
	T NormAvarage = 0;
	T NormDispersion = 0;

	T DeviationMax = 0;
	T DeviationAvarage = 0;

	int Size = 10;
	bool isStatLoaded = false;
	bool isModeSingle = false;
	bool isResultAvailable = false;
	void setModeSingle(bool OnOff) { isModeSingle = OnOff; }

    void clear(){QPair<T,T> Null(0,0); CoordMax = Null; CoordMin = Null; CoordAvarage = Null; CoordDispersion = Null;
	                                   NormMin = 0; NormMax = 0; NormAvarage = 0; 
									   std::fill(StatSample.begin(), StatSample.end(),Null); 
									   CurrentElement = StatSample.begin(); isStatLoaded = false; };

    void reset()
	{ 
         CoordMax.first  = -std::numeric_limits<T>::max(); //CoordAvarage.first = 0; CoordAvarage.second = 0; 
         CoordMax.second = -std::numeric_limits<T>::max();

         CoordMin.first  = std::numeric_limits<T>::max();
         CoordMin.second = std::numeric_limits<T>::max();

		 isStatLoaded = false; };

	bool isLoaded() { return isStatLoaded;};

	bool isValueRising() {return false;};

	             void setInput(const QPair<T,T>& Input);
	const QPair<T,T>& getOutput() { return CoordAvarage;};

	static T Norm(QPair<T,T> Coord) { return std::sqrt(std::pow(Coord.first,2) + std::pow(Coord.second,2)); }

	const QPair<T, T>& GetAvarageCoord() { return CoordAvarage;};
	const QPair<T, T>& GetMinCoord() { return CoordMin;};
	const QPair<T, T>& GetMaxCoord() { return CoordMax;};
	       QPair<T, T> GetRange() { return CoordMax - CoordMin;};

	const QPair<T, T>& GetDispersionCoord() { return CoordDispersion;};
	               T   GetDispersionNorm() { return Norm(CoordDispersion);};

		T GetMaxDeviation()     { return DeviationMax; };
		T GetAvarageDeviation() { return DeviationAvarage; }
	
	void CalcDispersion();
	void resetOnLoaded() { if(isLoaded()) reset(); }
};

template<typename T = float>
class StatisticNode : public PassCoordClass<T>
{
	public:
	StatisticNode() { };
	StatisticNode(int size) {SetSize(size);};
	void SetSize(int size) {NodeValue.SetSize(size); NodeCoord.SetSize(size);  }

	StatisticValue<T> NodeValue{10};
	StatisticCoord<T> NodeCoord{10};

	 const QPair<T, T>& getOutput() override                          { return NodeCoord.getOutput();};
	                void setInput(const QPair<T, T>& Coord) override  { Coord >> NodeCoord;};

	 const T& getValue() override              { return NodeValue.getValue();};
	     void setValue(const T& InputValue) override  { InputValue >> NodeValue; };

	 const T& GetAvarageValue()           { return NodeValue.GetAvarageValue();}
	 const QPair<T, T>& GetAvarageCoord() { return NodeCoord.GetAvarageCoord();}

	 bool isValueLoaded()   { return NodeValue.isLoaded();}
	 bool isCoordLoaded()   { return NodeCoord.isLoaded();}
	 bool isLoaded()        { return NodeCoord.isLoaded() || NodeValue.isLoaded();}
	 T GetDispersionNorm()  { return NodeCoord.GetDispersionNorm();}
	 T GetDispersionValue() { return NodeValue.GetDispersionValue();}
	 void reset() { NodeValue.reset(); NodeCoord.reset();}

	 void setModeSingle(bool OnOff) { NodeCoord.setModeSingle(OnOff); NodeValue.setModeSingle(OnOff); }
};
//================================================================================

template<typename T>
void StatisticValue<T>::setValue(T Input) 
{
	if(isModeSingle && isStatLoaded) return;

	if (ValueMin > Input) ValueMin = Input;
	if (ValueMax < Input) ValueMax = Input;

	ValueAvarage += Input / Size;
	ValueAvarage -= *CurrentElement / Size; 
	                *CurrentElement = Input; 
					 CurrentElement++; 

	if(CurrentElement == EndPos) {CurrentElement = StatSample.begin(); CalcDispersion(); isStatLoaded= true;}


};

template<typename T>
void StatisticValue<T>::CalcDispersion()
{
	ValueDispersion = 0;

	for(auto Value: StatSample)
	ValueDispersion += std::pow(Value - ValueAvarage, 2) / StatSample.size();
}

//================================================================================

template<typename T>
void StatisticCoord<T>::setInput(const QPair<T,T>& Input)
{
	if(isStatLoaded && isModeSingle ) return;

	if (CoordMin.first  > Input.first)  CoordMin.first  = Input.first;
	if (CoordMin.second > Input.second) CoordMin.second = Input.second;

	if (CoordMax.first  < Input.first)  CoordMax.first  = Input.first;
	if (CoordMax.second < Input.second) CoordMax.second = Input.second;

     CoordAvarage.first -= CurrentElement->first/Size;
    CoordAvarage.second -= CurrentElement->second/Size; 
	
     CoordAvarage.first += Input.first/Size;
    CoordAvarage.second += Input.second/Size;

	//qDebug() << MessageFilter << "[INPUT] " << Input.first << Input.second 
	//		   << "[LAST]"   << CurrentElement->first << CurrentElement->second
	//		   << "[AVG]"    << CoordAvarage.first << CoordAvarage.second;

	index++;
	*CurrentElement = Input; 
	 CurrentElement++; if(CurrentElement == EndPos) {CurrentElement = StatSample.begin(); CalcDispersion(); isStatLoaded = true;}

};


template<typename T>
void StatisticCoord<T>::CalcDispersion()
{
	CoordDispersion = QPair<T, T>(0, 0);
	DeviationAvarage = 0;

	QPair<T, T> CoordDeviation;
	std::vector<T> DeviationMeasures;

	for (auto& Coord : StatSample)
	{
		CoordDispersion.first += std::pow(Coord.first - CoordAvarage.first, 2) / StatSample.size();
		CoordDispersion.second += std::pow(Coord.second - CoordAvarage.second, 2) / StatSample.size();

		CoordDeviation = (Coord - CoordAvarage);
		DeviationAvarage += std::hypot(CoordDeviation.first,CoordDeviation.second)/StatSample.size();

		DeviationMeasures.push_back(std::hypot(CoordDeviation.first,CoordDeviation.second));
	}
		NormDispersion = std::hypot(CoordDispersion.first,CoordDispersion.second);
	    DeviationMax = *(std::max_element(DeviationMeasures.begin(),DeviationMeasures.end()));


	//qDebug() <<  "[ STAT COORD DEVIATE ] " << CoordDispersion.first << CoordDispersion.second 
	//		 <<  "[ AVARAGE ] " << CoordAvarage.first << CoordAvarage.second;

}

//================================================================================

template<typename T = float>
class StatisticGroup
{
public:
    StatisticGroup(int Count, int WindowSize) {};
    StatisticGroup(const StatisticGroup& Group) {};
    void operator=(const StatisticGroup& Group) {};

    std::map<int,StatisticNode<T>> Statistics;

    void reset() {};
    bool IsBestStatisticFaund() { return BestStatNumber != -1; };
    bool IsStatisticsLoaded() { return Statistics[Statistics.size()-1].isCoordLoaded();};
    void PerformAvailableData() {};

    friend void operator>>(double NewValue, StatisticGroup& StatObj) {};
    friend void operator>>(QPair<float,float> NewValue, StatisticGroup& StatObj) {};


    int BestStatNumber = 1;
    int BestStatNumberValue = 0;
    //std::map<int,StatisticNode<T> >::iterator CurrentStatistic;
    //std::map<int,StatisticNode<T> >::iterator endStatistic;
    //std::map<int,StatisticNode<T> >::iterator BeginStatistic;

    //std::function<int (std::map<int,StatisticNode<T>>::iterator,std::map<int,StatisticNode<T> >::iterator)> FindBestStatisticValue;
    //std::function<int (std::map<int,StatisticNode<T>>::iterator,std::map<int,StatisticNode<T> >::iterator)> FindBestStatisticCoord;
private:
    int GetBestStatisticsCoord() { return 0;};
    int GetBestStatisticsValue() { return 0;};


};


#endif // STAT_enGINE_H
