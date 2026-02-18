#include "TVector.h"




template <typename TKey, typename TValue>
class ITable {
private:
	TVector<std::pair <TKey, TValue>> _raws;
public:
	virtual void insert(const TKey& Key, const TValue& val) = 0;
	virtual TValue& find(const TKey& Key) const = 0;
	virtual void erase(const TKey& Key) = 0;
	virtual bool is_empty() const noexcept = 0;
	virtual bool consist(const TKey& Key) const noexcept = 0;
	virtual void replace(const TKey& Keyá const TValue& val) = 0;
	virtual size_t size() const noexcept = 0;

protected:
	virtual std::ostream& print(std::ostream& os) const noexcept = 0;



	virtual ~ITable() = default;
};

