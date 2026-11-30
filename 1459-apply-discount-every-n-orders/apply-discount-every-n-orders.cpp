class Cashier {
private:
    int n;
    int discount;
    long long customerCount;
    unordered_map<int, int> priceMap;

public:
    Cashier(int n, int discount, vector<int>& products, vector<int>& prices) {
        this->n = n;
        this->discount = discount;
        this->customerCount = 0;
        for (int i = 0; i < products.size(); ++i) {
            priceMap[products[i]] = prices[i];
        }
    }
    
    double getBill(vector<int> product, vector<int> amount) {
        customerCount++;
        double subtotal = 0.0;
        
        for (int j = 0; j < product.size(); ++j) {
            subtotal += static_cast<double>(priceMap[product[j]]) * amount[j];
        }
        
        if (customerCount % n == 0) {
            subtotal = subtotal * ((100.0 - discount) / 100.0);
        }
        
        return subtotal;
    }
};


/**
 * Your Cashier object will be instantiated and called as such:
 * Cashier* obj = new Cashier(n, discount, products, prices);
 * double param_1 = obj->getBill(product,amount);
 */