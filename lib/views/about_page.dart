import 'package:flutter/material.dart';
import 'package:get/get.dart';
import '../utils/constants.dart';

class AboutPage extends StatelessWidget {
  const AboutPage({Key? key}) : super(key: key);

  @override
  Widget build(BuildContext context) {
    return Scaffold(
      backgroundColor: const Color(AppConstants.backgroundColor),
      appBar: AppBar(
        title: const Text(
          'About',
          style: TextStyle(
            fontSize: AppConstants.fontSizeLarge,
            fontWeight: FontWeight.bold,
          ),
        ),
        backgroundColor: const Color(AppConstants.primaryColor),
        foregroundColor: Colors.white,
        elevation: 2,
      ),
      body: SingleChildScrollView(
        padding: const EdgeInsets.all(AppConstants.paddingMedium),
        child: Column(
          crossAxisAlignment: CrossAxisAlignment.center,
          children: [
            const SizedBox(height: AppConstants.marginLarge),
            
            // App Icon and Name
            _buildAppHeader(),
            const SizedBox(height: AppConstants.marginXLarge),
            
            // App Description
            _buildAppDescription(),
            const SizedBox(height: AppConstants.marginLarge),
            
            // Features Section
            _buildFeaturesSection(),
            const SizedBox(height: AppConstants.marginLarge),
            
            // Version Info
            _buildVersionInfo(),
            const SizedBox(height: AppConstants.marginLarge),
            
            // Developer Info
            _buildDeveloperInfo(),
            const SizedBox(height: AppConstants.marginLarge),
            
            // Credits Section
            _buildCreditsSection(),
            const SizedBox(height: AppConstants.marginXLarge),
          ],
        ),
      ),
    );
  }

  Widget _buildAppHeader() {
    return Column(
      children: [
        Container(
          width: 120,
          height: 120,
          decoration: BoxDecoration(
            gradient: const LinearGradient(
              colors: [
                Color(AppConstants.primaryColor),
                Color(AppConstants.darkPrimaryColor),
              ],
              begin: Alignment.topLeft,
              end: Alignment.bottomRight,
            ),
            borderRadius: BorderRadius.circular(AppConstants.radiusXLarge),
            boxShadow: [
              BoxShadow(
                color: const Color(AppConstants.primaryColor).withOpacity(0.3),
                blurRadius: 20,
                offset: const Offset(0, 10),
              ),
            ],
          ),
          child: const Icon(
            Icons.directions_car,
            size: 60,
            color: Colors.white,
          ),
        ),
        const SizedBox(height: AppConstants.marginMedium),
        const Text(
          AppConstants.appName,
          style: TextStyle(
            fontSize: AppConstants.fontSizeXXLarge,
            fontWeight: FontWeight.bold,
            color: Color(AppConstants.primaryColor),
          ),
        ),
        const SizedBox(height: AppConstants.marginSmall),
        Text(
          'Smart Car Management System',
          style: TextStyle(
            fontSize: AppConstants.fontSizeLarge,
            color: Colors.grey[600],
            fontWeight: FontWeight.w500,
          ),
        ),
      ],
    );
  }

  Widget _buildAppDescription() {
    return Card(
      elevation: 2,
      shape: RoundedRectangleBorder(
        borderRadius: BorderRadius.circular(AppConstants.radiusLarge),
      ),
      child: Padding(
        padding: const EdgeInsets.all(AppConstants.paddingLarge),
        child: Column(
          crossAxisAlignment: CrossAxisAlignment.start,
          children: [
            const Text(
              'About Car Manager',
              style: TextStyle(
                fontSize: AppConstants.fontSizeLarge,
                fontWeight: FontWeight.bold,
              ),
            ),
            const SizedBox(height: AppConstants.marginMedium),
            Text(
              'Car Manager is a comprehensive car management application built with Flutter and powered by GetX state management. '
              'It provides an intuitive interface for managing your vehicles with advanced control features inspired by '
              'modern car control systems.',
              style: TextStyle(
                fontSize: AppConstants.fontSizeMedium,
                color: Colors.grey[700],
                height: 1.5,
              ),
            ),
          ],
        ),
      ),
    );
  }

  Widget _buildFeaturesSection() {
    return Card(
      elevation: 2,
      shape: RoundedRectangleBorder(
        borderRadius: BorderRadius.circular(AppConstants.radiusLarge),
      ),
      child: Padding(
        padding: const EdgeInsets.all(AppConstants.paddingLarge),
        child: Column(
          crossAxisAlignment: CrossAxisAlignment.start,
          children: [
            const Text(
              'Key Features',
              style: TextStyle(
                fontSize: AppConstants.fontSizeLarge,
                fontWeight: FontWeight.bold,
              ),
            ),
            const SizedBox(height: AppConstants.marginMedium),
            _buildFeatureItem(
              Icons.directions_car,
              'Car Management',
              'Add, edit, and organize your vehicle collection',
            ),
            _buildFeatureItem(
              Icons.settings_remote,
              'Remote Control',
              'Control car functions like engine, lights, and A/C',
            ),
            _buildFeatureItem(
              Icons.speed,
              'Real-time Monitoring',
              'Monitor fuel level, temperature, and battery status',
            ),
            _buildFeatureItem(
              Icons.search,
              'Smart Search & Filter',
              'Find cars quickly with advanced filtering options',
            ),
            _buildFeatureItem(
              Icons.analytics,
              'Statistics Dashboard',
              'View comprehensive statistics and activity history',
            ),
            _buildFeatureItem(
              Icons.security,
              'Secure Storage',
              'All data stored securely on your device',
            ),
          ],
        ),
      ),
    );
  }

  Widget _buildFeatureItem(IconData icon, String title, String description) {
    return Padding(
      padding: const EdgeInsets.symmetric(vertical: AppConstants.marginSmall),
      child: Row(
        crossAxisAlignment: CrossAxisAlignment.start,
        children: [
          Container(
            padding: const EdgeInsets.all(8),
            decoration: BoxDecoration(
              color: const Color(AppConstants.primaryColor).withOpacity(0.1),
              borderRadius: BorderRadius.circular(AppConstants.radiusMedium),
            ),
            child: Icon(
              icon,
              color: const Color(AppConstants.primaryColor),
              size: 24,
            ),
          ),
          const SizedBox(width: AppConstants.marginMedium),
          Expanded(
            child: Column(
              crossAxisAlignment: CrossAxisAlignment.start,
              children: [
                Text(
                  title,
                  style: const TextStyle(
                    fontSize: AppConstants.fontSizeMedium,
                    fontWeight: FontWeight.w600,
                  ),
                ),
                const SizedBox(height: 4),
                Text(
                  description,
                  style: TextStyle(
                    fontSize: AppConstants.fontSizeSmall,
                    color: Colors.grey[600],
                  ),
                ),
              ],
            ),
          ),
        ],
      ),
    );
  }

  Widget _buildVersionInfo() {
    return Card(
      elevation: 2,
      shape: RoundedRectangleBorder(
        borderRadius: BorderRadius.circular(AppConstants.radiusLarge),
      ),
      child: Padding(
        padding: const EdgeInsets.all(AppConstants.paddingLarge),
        child: Column(
          crossAxisAlignment: CrossAxisAlignment.start,
          children: [
            const Text(
              'Version Information',
              style: TextStyle(
                fontSize: AppConstants.fontSizeLarge,
                fontWeight: FontWeight.bold,
              ),
            ),
            const SizedBox(height: AppConstants.marginMedium),
            _buildInfoRow('Version', AppConstants.appVersion),
            _buildInfoRow('Build', '2024.01.001'),
            _buildInfoRow('Framework', 'Flutter 3.x'),
            _buildInfoRow('State Management', 'GetX'),
            _buildInfoRow('Platform', 'iOS & Android'),
          ],
        ),
      ),
    );
  }

  Widget _buildDeveloperInfo() {
    return Card(
      elevation: 2,
      shape: RoundedRectangleBorder(
        borderRadius: BorderRadius.circular(AppConstants.radiusLarge),
      ),
      child: Padding(
        padding: const EdgeInsets.all(AppConstants.paddingLarge),
        child: Column(
          crossAxisAlignment: CrossAxisAlignment.start,
          children: [
            const Text(
              'Developer Information',
              style: TextStyle(
                fontSize: AppConstants.fontSizeLarge,
                fontWeight: FontWeight.bold,
              ),
            ),
            const SizedBox(height: AppConstants.marginMedium),
            _buildInfoRow('Developer', 'Car Manager Team'),
            _buildInfoRow('Email', 'support@carmanager.com'),
            _buildInfoRow('Website', 'www.carmanager.com'),
            _buildInfoRow('License', 'MIT License'),
          ],
        ),
      ),
    );
  }

  Widget _buildCreditsSection() {
    return Card(
      elevation: 2,
      shape: RoundedRectangleBorder(
        borderRadius: BorderRadius.circular(AppConstants.radiusLarge),
      ),
      child: Padding(
        padding: const EdgeInsets.all(AppConstants.paddingLarge),
        child: Column(
          crossAxisAlignment: CrossAxisAlignment.start,
          children: [
            const Text(
              'Credits & Acknowledgments',
              style: TextStyle(
                fontSize: AppConstants.fontSizeLarge,
                fontWeight: FontWeight.bold,
              ),
            ),
            const SizedBox(height: AppConstants.marginMedium),
            Text(
              'This app was inspired by the Car Controller GetX Flutter project by Hamad Anwar. '
              'Special thanks to the Flutter community and all open-source contributors.',
              style: TextStyle(
                fontSize: AppConstants.fontSizeMedium,
                color: Colors.grey[700],
                height: 1.5,
              ),
            ),
            const SizedBox(height: AppConstants.marginMedium),
            const Text(
              'Libraries & Frameworks:',
              style: TextStyle(
                fontSize: AppConstants.fontSizeMedium,
                fontWeight: FontWeight.w600,
              ),
            ),
            const SizedBox(height: AppConstants.marginSmall),
            _buildCreditItem('Flutter', 'UI Framework'),
            _buildCreditItem('GetX', 'State Management'),
            _buildCreditItem('Shared Preferences', 'Local Storage'),
            _buildCreditItem('UUID', 'Unique Identifiers'),
            _buildCreditItem('JSON Annotation', 'Data Serialization'),
          ],
        ),
      ),
    );
  }

  Widget _buildInfoRow(String label, String value) {
    return Padding(
      padding: const EdgeInsets.symmetric(vertical: 4),
      child: Row(
        crossAxisAlignment: CrossAxisAlignment.start,
        children: [
          SizedBox(
            width: 100,
            child: Text(
              label,
              style: TextStyle(
                fontSize: AppConstants.fontSizeMedium,
                color: Colors.grey[600],
                fontWeight: FontWeight.w500,
              ),
            ),
          ),
          const Text(': '),
          Expanded(
            child: Text(
              value,
              style: const TextStyle(
                fontSize: AppConstants.fontSizeMedium,
                fontWeight: FontWeight.w600,
              ),
            ),
          ),
        ],
      ),
    );
  }

  Widget _buildCreditItem(String name, String description) {
    return Padding(
      padding: const EdgeInsets.symmetric(vertical: 2),
      child: Row(
        crossAxisAlignment: CrossAxisAlignment.start,
        children: [
          const Text('• '),
          Expanded(
            child: RichText(
              text: TextSpan(
                style: TextStyle(
                  fontSize: AppConstants.fontSizeSmall,
                  color: Colors.grey[700],
                ),
                children: [
                  TextSpan(
                    text: name,
                    style: const TextStyle(fontWeight: FontWeight.w600),
                  ),
                  TextSpan(text: ' - $description'),
                ],
              ),
            ),
          ),
        ],
      ),
    );
  }
}