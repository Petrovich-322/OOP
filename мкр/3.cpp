#include <iostream>

class Printer 
{
    public:
        virtual void print(std::string text) 
        {
            std::cout << "Printing a document " << text << std::endl;
        }
};
    
class OldPrinter 
{
    public:
        void printText(std::string text) 
        {
            std::cout << "Printing a document " << text << std::endl;
        }
};

class PrinterAdapter : public Printer 
{
    private:
        OldPrinter oldPrinter;
    public:
        PrinterAdapter(const OldPrinter& printer): oldPrinter(printer) {}

        void print(std::string text) override
        {
            oldPrinter.printText(text);
        }

};

int main()
{
    OldPrinter oldPrinter;
    Printer printer;
    PrinterAdapter adapter(oldPrinter);

    oldPrinter.printText("Old Printer");
    printer.print("New Printer");
    adapter.print("Adapter Printer");
    
    return 0;   
}