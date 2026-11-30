class Cashier {
public:
    unordered_map<int,int>mp;
    int customerNo = 0;
    double discount = 0;
    int n;
    Cashier(int n, int discount, vector<int>& products, vector<int>& prices) {
        for(int i = 0;i<products.size();i++){
            mp[products[i]] = prices[i];
        }
        this->discount = ((100 - (1.0 * discount))/100);
        this->n = n;
    }
    
    double getBill(vector<int> product, vector<int> amount) {
        customerNo++;
        double bill = 0;
        for(int i = 0;i<product.size();i++){
            bill += (mp[product[i]] * amount[i]);
        }
        if(customerNo % n == 0)return bill * discount;
        return bill;
    }
};

/**
 * Your Cashier object will be instantiated and called as such:
 * Cashier* obj = new Cashier(n, discount, products, prices);
 * double param_1 = obj->getBill(product,amount);
 */