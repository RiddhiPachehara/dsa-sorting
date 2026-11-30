class Cashier {
private:
    int n;
    int discount;
    int customerCount;
    unordered_map<int, int> productPrices;
    double discountMultiplier;

public:
    Cashier(int n, int discount, vector<int>& products, vector<int>& prices) {
        this->n = n;
        this->discount = discount;
        this->customerCount = 0;
        this->discountMultiplier = (100.0 - discount) / 100.0;
        
        for (size_t i = 0; i < products.size(); ++i) {
            productPrices[products[i]] = prices[i];
        }
    }
    
    double getBill(const vector<int>& product, const vector<int>& amount) {
        customerCount++;
        double subtotal = 0.0;
        
        for (size_t i = 0; i < product.size(); ++i) {
            subtotal += (double)productPrices[product[i]] * amount[i];
        }
        
        if (customerCount % n == 0) {
            return subtotal * discountMultiplier;
        }
        
        return subtotal;
    }
};
