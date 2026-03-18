#include <iostream>
#include <fstream>





class Data
{
public:
    Data(std::string data)
        : data_(std::move(data)) {}

    const std::string getData() const
    { 
        return data_;
    }

private:
    std::string data_;
};





class IPrintable
{
public:
    virtual ~IPrintable() = default;
    virtual std::string print() const = 0;
};





class PrintAsHTML : public IPrintable
{
public:
    PrintAsHTML(const Data& data) : data_(&data) {}

    std::string print() const override
    {
        return "<html>" + data_->getData() + "<html/>";
    }

private:
    const Data* data_;
};

class PrintAsText : public IPrintable
{
public:
    PrintAsText(const Data& data) : data_(&data) {}

    std::string print() const override
    {
        return data_->getData();
    }

private:
    const Data* data_;
};

class PrintAsJSON : public IPrintable
{
public:
    PrintAsJSON(const Data& data) : data_(&data) {}

    std::string print() const override
    {
        return "{ \"data\": \"" + data_->getData() + "\"}";
    }

private:
    const Data* data_;
};





void saveTo(std::ostream& file, const IPrintable* printable)
{
    file << printable->print();
}





int main()
{
    Data data("some data");
    PrintAsText text(data);
    saveTo(std::cout, &text);

	return EXIT_SUCCESS;
}