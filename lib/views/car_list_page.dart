import 'package:flutter/material.dart';
import 'package:get/get.dart';
import '../controllers/car_controller.dart';
import '../utils/constants.dart';
import '../widgets/car_card.dart';

class CarListPage extends StatelessWidget {
  const CarListPage({Key? key}) : super(key: key);

  @override
  Widget build(BuildContext context) {
    final CarController carController = Get.find<CarController>();

    return Scaffold(
      backgroundColor: const Color(AppConstants.backgroundColor),
      appBar: AppBar(
        title: const Text(
          'My Cars',
          style: TextStyle(
            fontSize: AppConstants.fontSizeXLarge,
            fontWeight: FontWeight.bold,
          ),
        ),
        backgroundColor: const Color(AppConstants.primaryColor),
        foregroundColor: Colors.white,
        elevation: 2,
        actions: [
          IconButton(
            icon: const Icon(Icons.add),
            onPressed: () => Get.toNamed('/add-car'),
            tooltip: 'Add Car',
          ),
          IconButton(
            icon: const Icon(Icons.filter_list),
            onPressed: () => _showFilterDialog(context, carController),
            tooltip: 'Filter',
          ),
        ],
      ),
      body: Column(
        children: [
          // Search Bar
          _buildSearchBar(carController),
          
          // Active Filters
          Obx(() => _buildActiveFilters(carController)),
          
          // Car List
          Expanded(
            child: RefreshIndicator(
              onRefresh: () => carController.loadCars(),
              child: Obx(() {
                if (carController.isLoading) {
                  return const Center(
                    child: CircularProgressIndicator(),
                  );
                }
                
                if (carController.filteredCars.isEmpty) {
                  return _buildEmptyState(carController);
                }
                
                return ListView.builder(
                  padding: const EdgeInsets.all(AppConstants.paddingMedium),
                  itemCount: carController.filteredCars.length,
                  itemBuilder: (context, index) {
                    final car = carController.filteredCars[index];
                    return CarCard(
                      car: car,
                      onTap: () {
                        carController.selectCar(car);
                        Get.toNamed('/car-details', arguments: car);
                      },
                      onControlTap: () {
                        carController.selectCar(car);
                        Get.toNamed('/car-control');
                      },
                      onEditTap: () => Get.toNamed('/edit-car', arguments: car),
                      onDeleteTap: () => _showDeleteConfirmation(context, carController, car.id),
                    );
                  },
                );
              }),
            ),
          ),
        ],
      ),
      floatingActionButton: FloatingActionButton(
        onPressed: () => Get.toNamed('/add-car'),
        backgroundColor: const Color(AppConstants.primaryColor),
        foregroundColor: Colors.white,
        child: const Icon(Icons.add),
      ),
    );
  }

  Widget _buildSearchBar(CarController carController) {
    return Container(
      padding: const EdgeInsets.all(AppConstants.paddingMedium),
      color: Colors.white,
      child: TextField(
        onChanged: (value) => carController.setSearchQuery(value),
        decoration: InputDecoration(
          hintText: 'Search cars...',
          prefixIcon: Icon(
            Icons.search,
            color: Colors.grey.shade600,
          ),
          suffixIcon: Obx(() {
            if (carController.searchQuery.isNotEmpty) {
              return IconButton(
                icon: Icon(
                  Icons.clear,
                  color: Colors.grey.shade600,
                ),
                onPressed: () => carController.setSearchQuery(''),
              );
            }
            return const SizedBox.shrink();
          }),
          border: OutlineInputBorder(
            borderRadius: BorderRadius.circular(AppConstants.radiusMedium),
            borderSide: BorderSide.none,
          ),
          filled: true,
          fillColor: const Color(AppConstants.backgroundColor),
          contentPadding: const EdgeInsets.symmetric(
            horizontal: AppConstants.paddingMedium,
            vertical: AppConstants.paddingSmall,
          ),
        ),
      ),
    );
  }

  Widget _buildActiveFilters(CarController carController) {
    final hasFilters = carController.selectedBrand != 'All' ||
        carController.selectedFuelType != 'All' ||
        carController.minPrice > 0 ||
        carController.maxPrice < 100000;

    if (!hasFilters) {
      return const SizedBox.shrink();
    }

    return Container(
      width: double.infinity,
      padding: const EdgeInsets.symmetric(
        horizontal: AppConstants.paddingMedium,
        vertical: AppConstants.paddingSmall,
      ),
      color: Colors.white,
      child: Column(
        crossAxisAlignment: CrossAxisAlignment.start,
        children: [
          Row(
            children: [
              Text(
                'Active Filters:',
                style: TextStyle(
                  fontSize: AppConstants.fontSizeSmall,
                  color: Colors.grey.shade600,
                  fontWeight: FontWeight.w500,
                ),
              ),
              const Spacer(),
              TextButton(
                onPressed: () => carController.clearFilters(),
                child: const Text(
                  'Clear All',
                  style: TextStyle(
                    fontSize: AppConstants.fontSizeSmall,
                    color: Color(AppConstants.primaryColor),
                  ),
                ),
              ),
            ],
          ),
          Wrap(
            spacing: 8,
            runSpacing: 4,
            children: [
              if (carController.selectedBrand != 'All')
                _buildFilterChip(
                  carController.selectedBrand,
                  () => carController.setSelectedBrand('All'),
                ),
              if (carController.selectedFuelType != 'All')
                _buildFilterChip(
                  carController.selectedFuelType,
                  () => carController.setSelectedFuelType('All'),
                ),
              if (carController.minPrice > 0 || carController.maxPrice < 100000)
                _buildFilterChip(
                  '\$${carController.minPrice.toInt()} - \$${carController.maxPrice.toInt()}',
                  () => carController.setPriceRange(0, 100000),
                ),
            ],
          ),
        ],
      ),
    );
  }

  Widget _buildFilterChip(String label, VoidCallback onDeleted) {
    return Chip(
      label: Text(
        label,
        style: const TextStyle(
          fontSize: AppConstants.fontSizeSmall,
          color: Color(AppConstants.primaryColor),
        ),
      ),
      deleteIcon: const Icon(
        Icons.close,
        size: 16,
        color: Color(AppConstants.primaryColor),
      ),
      onDeleted: onDeleted,
      backgroundColor: const Color(AppConstants.primaryColor).withOpacity(0.1),
      side: const BorderSide(
        color: Color(AppConstants.primaryColor),
        width: 1,
      ),
    );
  }

  Widget _buildEmptyState(CarController carController) {
    final hasSearchOrFilters = carController.searchQuery.isNotEmpty ||
        carController.selectedBrand != 'All' ||
        carController.selectedFuelType != 'All';

    return Center(
      child: Padding(
        padding: const EdgeInsets.all(AppConstants.paddingXLarge),
        child: Column(
          mainAxisAlignment: MainAxisAlignment.center,
          children: [
            Icon(
              hasSearchOrFilters ? Icons.search_off : Icons.directions_car_outlined,
              size: 80,
              color: Colors.grey[400],
            ),
            const SizedBox(height: AppConstants.marginLarge),
            Text(
              hasSearchOrFilters ? 'No Cars Found' : 'No Cars Added Yet',
              style: TextStyle(
                fontSize: AppConstants.fontSizeXLarge,
                fontWeight: FontWeight.bold,
                color: Colors.grey[600],
              ),
            ),
            const SizedBox(height: AppConstants.marginMedium),
            Text(
              hasSearchOrFilters
                  ? 'Try adjusting your search or filters'
                  : 'Add your first car to get started',
              style: TextStyle(
                fontSize: AppConstants.fontSizeMedium,
                color: Colors.grey[500],
              ),
              textAlign: TextAlign.center,
            ),
            const SizedBox(height: AppConstants.marginLarge),
            if (hasSearchOrFilters)
              OutlinedButton(
                onPressed: () => carController.clearFilters(),
                style: OutlinedButton.styleFrom(
                  foregroundColor: const Color(AppConstants.primaryColor),
                  side: const BorderSide(color: Color(AppConstants.primaryColor)),
                ),
                child: const Text('Clear Filters'),
              )
            else
              ElevatedButton.icon(
                onPressed: () => Get.toNamed('/add-car'),
                icon: const Icon(Icons.add),
                label: const Text('Add Your First Car'),
                style: ElevatedButton.styleFrom(
                  backgroundColor: const Color(AppConstants.primaryColor),
                  foregroundColor: Colors.white,
                  padding: const EdgeInsets.symmetric(
                    horizontal: AppConstants.paddingLarge,
                    vertical: AppConstants.paddingMedium,
                  ),
                ),
              ),
          ],
        ),
      ),
    );
  }

  void _showFilterDialog(BuildContext context, CarController carController) {
    showDialog(
      context: context,
      builder: (BuildContext context) {
        return AlertDialog(
          title: const Text('Filter Cars'),
          content: SizedBox(
            width: double.maxFinite,
            child: Column(
              mainAxisSize: MainAxisSize.min,
              crossAxisAlignment: CrossAxisAlignment.start,
              children: [
                // Brand Filter
                const Text(
                  'Brand',
                  style: TextStyle(
                    fontSize: AppConstants.fontSizeMedium,
                    fontWeight: FontWeight.w600,
                  ),
                ),
                const SizedBox(height: 8),
                Obx(() => DropdownButtonFormField<String>(
                  value: carController.selectedBrand,
                  decoration: InputDecoration(
                    border: OutlineInputBorder(
                      borderRadius: BorderRadius.circular(AppConstants.radiusMedium),
                    ),
                    contentPadding: const EdgeInsets.symmetric(
                      horizontal: AppConstants.paddingMedium,
                      vertical: AppConstants.paddingSmall,
                    ),
                  ),
                  items: carController.availableBrands.map((brand) {
                    return DropdownMenuItem<String>(
                      value: brand,
                      child: Text(brand),
                    );
                  }).toList(),
                  onChanged: (value) {
                    if (value != null) {
                      carController.setSelectedBrand(value);
                    }
                  },
                )),
                
                const SizedBox(height: AppConstants.marginMedium),
                
                // Fuel Type Filter
                const Text(
                  'Fuel Type',
                  style: TextStyle(
                    fontSize: AppConstants.fontSizeMedium,
                    fontWeight: FontWeight.w600,
                  ),
                ),
                const SizedBox(height: 8),
                Obx(() => DropdownButtonFormField<String>(
                  value: carController.selectedFuelType,
                  decoration: InputDecoration(
                    border: OutlineInputBorder(
                      borderRadius: BorderRadius.circular(AppConstants.radiusMedium),
                    ),
                    contentPadding: const EdgeInsets.symmetric(
                      horizontal: AppConstants.paddingMedium,
                      vertical: AppConstants.paddingSmall,
                    ),
                  ),
                  items: carController.availableFuelTypes.map((fuelType) {
                    return DropdownMenuItem<String>(
                      value: fuelType,
                      child: Text(fuelType),
                    );
                  }).toList(),
                  onChanged: (value) {
                    if (value != null) {
                      carController.setSelectedFuelType(value);
                    }
                  },
                )),
                
                const SizedBox(height: AppConstants.marginMedium),
                
                // Price Range Filter
                const Text(
                  'Price Range',
                  style: TextStyle(
                    fontSize: AppConstants.fontSizeMedium,
                    fontWeight: FontWeight.w600,
                  ),
                ),
                const SizedBox(height: 8),
                Obx(() => Column(
                  children: [
                    Text(
                      '\$${carController.minPrice.toInt()} - \$${carController.maxPrice.toInt()}',
                      style: const TextStyle(
                        fontSize: AppConstants.fontSizeMedium,
                        fontWeight: FontWeight.w500,
                      ),
                    ),
                    RangeSlider(
                      values: RangeValues(carController.minPrice, carController.maxPrice),
                      min: 0,
                      max: 100000,
                      divisions: 20,
                      labels: RangeLabels(
                        '\$${carController.minPrice.toInt()}',
                        '\$${carController.maxPrice.toInt()}',
                      ),
                      onChanged: (RangeValues values) {
                        carController.setPriceRange(values.start, values.end);
                      },
                    ),
                  ],
                )),
              ],
            ),
          ),
          actions: [
            TextButton(
              onPressed: () => carController.clearFilters(),
              child: const Text('Clear All'),
            ),
            TextButton(
              onPressed: () => Navigator.of(context).pop(),
              child: const Text('Done'),
            ),
          ],
        );
      },
    );
  }

  void _showDeleteConfirmation(BuildContext context, CarController carController, String carId) {
    showDialog(
      context: context,
      builder: (BuildContext context) {
        return AlertDialog(
          title: const Text('Delete Car'),
          content: const Text(
            'Are you sure you want to delete this car? This action cannot be undone.',
          ),
          actions: [
            TextButton(
              onPressed: () => Navigator.of(context).pop(),
              child: const Text('Cancel'),
            ),
            TextButton(
              onPressed: () {
                Navigator.of(context).pop();
                carController.deleteCar(carId);
              },
              style: TextButton.styleFrom(
                foregroundColor: const Color(AppConstants.errorColor),
              ),
              child: const Text('Delete'),
            ),
          ],
        );
      },
    );
  }
}